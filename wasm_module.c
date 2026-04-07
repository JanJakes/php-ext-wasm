#include "php_wasm.h"
#include <Zend/zend_exceptions.h>
#include <main/php_streams.h>
#include <wasmtime.h>

/* ---- Class entry ---- */

zend_class_entry *wasm_ce_Module;


/* ---- Object lifecycle ---- */

zend_object *php_wasm_module_create_object(zend_class_entry *ce)
{
	php_wasm_module_t *intern = zend_object_alloc(sizeof(php_wasm_module_t), ce);
	intern->module = NULL;
	ZVAL_UNDEF(&intern->engine);
	zend_object_std_init(&intern->std, ce);
	object_properties_init(&intern->std, ce);
	return &intern->std;
}

void php_wasm_module_free_obj(zend_object *object)
{
	php_wasm_module_t *intern = php_wasm_module_from_obj(object);
	if (intern->module) {
		wasmtime_module_delete(intern->module);
		intern->module = NULL;
	}
	zval_ptr_dtor(&intern->engine);
	zend_object_std_dtor(&intern->std);
}

/* ---- Helpers ---- */

static void php_wasm_throw_wasmtime_error(
	zend_class_entry *ce, wasmtime_error_t *error)
{
	wasm_message_t msg;
	wasmtime_error_message(error, &msg);
	zend_throw_exception_ex(ce, 0, "%.*s", (int)msg.size, msg.data);
	wasm_byte_vec_delete(&msg);
	wasmtime_error_delete(error);
}

/*
 * Build an externtype description as an associative array.
 *
 * For functions: ["kind" => "func", "type" => FuncType]
 * For globals:   ["kind" => "global", "type" => GlobalType]
 * For memories:  ["kind" => "memory", "min" => N, "max" => N|-1]
 * For tables:    ["kind" => "table", "element" => ValType, "min" => N, "max" => N|-1]
 */
static void php_wasm_externtype_to_array(
	const wasm_externtype_t *type, zval *result)
{
	array_init(result);

	switch (wasm_externtype_kind(type)) {
	case WASM_EXTERN_FUNC: {
		add_assoc_string(result, "kind", "func");

		const wasm_functype_t *ft = wasm_externtype_as_functype_const(type);
		/* Create a FuncType PHP object wrapping a clone */
		zval functype_zv;
		object_init_ex(&functype_zv, wasm_ce_FuncType);
		php_wasm_functype_t *ft_intern = Z_WASM_FUNCTYPE_P(&functype_zv);
		ft_intern->functype = wasm_functype_copy(ft);
		add_assoc_zval(result, "type", &functype_zv);
		break;
	}
	case WASM_EXTERN_GLOBAL: {
		add_assoc_string(result, "kind", "global");

		const wasm_globaltype_t *gt = wasm_externtype_as_globaltype_const(type);
		zval globaltype_zv;
		object_init_ex(&globaltype_zv, wasm_ce_GlobalType);
		php_wasm_globaltype_t *gt_intern = Z_WASM_GLOBALTYPE_P(&globaltype_zv);
		/* The globaltype pointer is borrowed from the externtype; clone it. */
		gt_intern->globaltype = wasm_globaltype_copy(gt);
		gt_intern->owned = true;
		add_assoc_zval(result, "type", &globaltype_zv);
		break;
	}
	case WASM_EXTERN_MEMORY: {
		add_assoc_string(result, "kind", "memory");

		const wasm_memorytype_t *mt = wasm_externtype_as_memorytype_const(type);
		const wasm_limits_t *limits = wasm_memorytype_limits(mt);
		add_assoc_long(result, "min", limits->min);
		add_assoc_long(result, "max",
			limits->max == wasm_limits_max_default ? -1 : (zend_long)limits->max);
		break;
	}
	case WASM_EXTERN_TABLE: {
		add_assoc_string(result, "kind", "table");

		const wasm_tabletype_t *tt = wasm_externtype_as_tabletype_const(type);
		const wasm_valtype_t *elem = wasm_tabletype_element(tt);
		wasm_valkind_t kind = wasm_valtype_kind(elem);
		zval valtype_zv;
		php_wasm_valkind_to_valtype_zval(kind, &valtype_zv);
		add_assoc_zval(result, "element", &valtype_zv);

		const wasm_limits_t *limits = wasm_tabletype_limits(tt);
		add_assoc_long(result, "min", limits->min);
		add_assoc_long(result, "max",
			limits->max == wasm_limits_max_default ? -1 : (zend_long)limits->max);
		break;
	}
	}
}

/* ---- Methods ---- */

PHP_METHOD(Wasm_Module, __construct)
{
	zval *engine_zv;
	zend_string *wasm;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(engine_zv, wasm_ce_Engine)
		Z_PARAM_STR(wasm)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_module_t *intern = php_wasm_module_from_obj(Z_OBJ_P(ZEND_THIS));
	php_wasm_engine_t *engine_intern = Z_WASM_ENGINE_P(engine_zv);

	wasmtime_error_t *error = wasmtime_module_new(
		engine_intern->engine,
		(uint8_t *)ZSTR_VAL(wasm), ZSTR_LEN(wasm),
		&intern->module);
	if (error) {
		php_wasm_throw_wasmtime_error(wasm_ce_CompileException, error);
		RETURN_THROWS();
	}

	ZVAL_COPY(&intern->engine, engine_zv);
}

PHP_METHOD(Wasm_Module, fromFile)
{
	zval *engine_zv;
	zend_string *path;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(engine_zv, wasm_ce_Engine)
		Z_PARAM_PATH_STR(path)
	ZEND_PARSE_PARAMETERS_END();

	php_stream *stream = php_stream_open_wrapper(
		ZSTR_VAL(path), "rb", REPORT_ERRORS, NULL);
	if (!stream) {
		if (!EG(exception)) {
			zend_throw_exception_ex(wasm_ce_CompileException, 0,
				"Failed to open file: %s", ZSTR_VAL(path));
		}
		RETURN_THROWS();
	}

	zend_string *contents = php_stream_copy_to_mem(stream, PHP_STREAM_COPY_ALL, 0);
	php_stream_close(stream);

	if (!contents) {
		zend_throw_exception_ex(wasm_ce_CompileException, 0,
			"Failed to read file: %s", ZSTR_VAL(path));
		RETURN_THROWS();
	}

	php_wasm_engine_t *engine_intern = Z_WASM_ENGINE_P(engine_zv);

	object_init_ex(return_value, wasm_ce_Module);
	php_wasm_module_t *intern = Z_WASM_MODULE_P(return_value);

	wasmtime_error_t *error = wasmtime_module_new(
		engine_intern->engine,
		(uint8_t *)ZSTR_VAL(contents), ZSTR_LEN(contents),
		&intern->module);
	zend_string_release(contents);

	if (error) {
		php_wasm_throw_wasmtime_error(wasm_ce_CompileException, error);
		RETURN_THROWS();
	}

	ZVAL_COPY(&intern->engine, engine_zv);
}

PHP_METHOD(Wasm_Module, fromWat)
{
	zval *engine_zv;
	zend_string *wat;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(engine_zv, wasm_ce_Engine)
		Z_PARAM_STR(wat)
	ZEND_PARSE_PARAMETERS_END();

	wasm_byte_vec_t wasm_bytes;
	wasmtime_error_t *error = wasmtime_wat2wasm(
		ZSTR_VAL(wat), ZSTR_LEN(wat), &wasm_bytes);
	if (error) {
		php_wasm_throw_wasmtime_error(wasm_ce_CompileException, error);
		RETURN_THROWS();
	}

	php_wasm_engine_t *engine_intern = Z_WASM_ENGINE_P(engine_zv);

	object_init_ex(return_value, wasm_ce_Module);
	php_wasm_module_t *intern = Z_WASM_MODULE_P(return_value);

	error = wasmtime_module_new(
		engine_intern->engine,
		(uint8_t *)wasm_bytes.data, wasm_bytes.size,
		&intern->module);
	wasm_byte_vec_delete(&wasm_bytes);

	if (error) {
		php_wasm_throw_wasmtime_error(wasm_ce_CompileException, error);
		RETURN_THROWS();
	}

	ZVAL_COPY(&intern->engine, engine_zv);
}

PHP_METHOD(Wasm_Module, serialize)
{
	ZEND_PARSE_PARAMETERS_NONE();

	php_wasm_module_t *intern = php_wasm_module_from_obj(Z_OBJ_P(ZEND_THIS));

	wasm_byte_vec_t bytes;
	wasmtime_error_t *error = wasmtime_module_serialize(intern->module, &bytes);
	if (error) {
		php_wasm_throw_wasmtime_error(wasm_ce_Exception, error);
		RETURN_THROWS();
	}

	RETVAL_STRINGL(bytes.data, bytes.size);
	wasm_byte_vec_delete(&bytes);
}

PHP_METHOD(Wasm_Module, serializeToFile)
{
	zend_string *path;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_PATH_STR(path)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_module_t *intern = php_wasm_module_from_obj(Z_OBJ_P(ZEND_THIS));

	wasm_byte_vec_t bytes;
	wasmtime_error_t *error = wasmtime_module_serialize(intern->module, &bytes);
	if (error) {
		php_wasm_throw_wasmtime_error(wasm_ce_Exception, error);
		RETURN_THROWS();
	}

	php_stream *stream = php_stream_open_wrapper(
		ZSTR_VAL(path), "wb", REPORT_ERRORS, NULL);
	if (!stream) {
		wasm_byte_vec_delete(&bytes);
		RETURN_THROWS();
	}

	size_t written = php_stream_write(stream, bytes.data, bytes.size);
	if (written != bytes.size) {
		wasm_byte_vec_delete(&bytes);
		php_stream_close(stream);
		zend_throw_exception(wasm_ce_Exception, "Failed to write serialized module to file", 0);
		RETURN_THROWS();
	}

	php_stream_close(stream);
	wasm_byte_vec_delete(&bytes);
}

PHP_METHOD(Wasm_Module, deserialize)
{
	zval *engine_zv;
	zend_string *bytes;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(engine_zv, wasm_ce_Engine)
		Z_PARAM_STR(bytes)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_engine_t *engine_intern = Z_WASM_ENGINE_P(engine_zv);

	object_init_ex(return_value, wasm_ce_Module);
	php_wasm_module_t *intern = Z_WASM_MODULE_P(return_value);

	wasmtime_error_t *error = wasmtime_module_deserialize(
		engine_intern->engine,
		(uint8_t *)ZSTR_VAL(bytes), ZSTR_LEN(bytes),
		&intern->module);
	if (error) {
		php_wasm_throw_wasmtime_error(wasm_ce_CompileException, error);
		RETURN_THROWS();
	}

	ZVAL_COPY(&intern->engine, engine_zv);
}

PHP_METHOD(Wasm_Module, deserializeFromFile)
{
	zval *engine_zv;
	zend_string *path;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(engine_zv, wasm_ce_Engine)
		Z_PARAM_PATH_STR(path)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_engine_t *engine_intern = Z_WASM_ENGINE_P(engine_zv);

	object_init_ex(return_value, wasm_ce_Module);
	php_wasm_module_t *intern = Z_WASM_MODULE_P(return_value);

	wasmtime_error_t *error = wasmtime_module_deserialize_file(
		engine_intern->engine, ZSTR_VAL(path), &intern->module);
	if (error) {
		php_wasm_throw_wasmtime_error(wasm_ce_CompileException, error);
		RETURN_THROWS();
	}

	ZVAL_COPY(&intern->engine, engine_zv);
}

PHP_METHOD(Wasm_Module, exports)
{
	ZEND_PARSE_PARAMETERS_NONE();

	php_wasm_module_t *intern = php_wasm_module_from_obj(Z_OBJ_P(ZEND_THIS));

	wasm_exporttype_vec_t exports;
	wasmtime_module_exports(intern->module, &exports);

	array_init_size(return_value, exports.size);

	for (size_t i = 0; i < exports.size; i++) {
		const wasm_exporttype_t *et = exports.data[i];
		const wasm_name_t *name = wasm_exporttype_name(et);
		const wasm_externtype_t *type = wasm_exporttype_type(et);

		zval entry;
		php_wasm_externtype_to_array(type, &entry);

		zend_string *key = zend_string_init(name->data, name->size, 0);
		zend_hash_add_new(Z_ARRVAL_P(return_value), key, &entry);
		zend_string_release(key);
	}

	wasm_exporttype_vec_delete(&exports);
}

PHP_METHOD(Wasm_Module, imports)
{
	ZEND_PARSE_PARAMETERS_NONE();

	php_wasm_module_t *intern = php_wasm_module_from_obj(Z_OBJ_P(ZEND_THIS));

	wasm_importtype_vec_t imports;
	wasmtime_module_imports(intern->module, &imports);

	array_init_size(return_value, imports.size);

	for (size_t i = 0; i < imports.size; i++) {
		const wasm_importtype_t *it = imports.data[i];
		const wasm_name_t *module_name = wasm_importtype_module(it);
		const wasm_name_t *name = wasm_importtype_name(it);
		const wasm_externtype_t *type = wasm_importtype_type(it);

		zval entry;
		php_wasm_externtype_to_array(type, &entry);

		/* Add module and name fields */
		add_assoc_stringl(&entry, "module",
			module_name->data, module_name->size);
		add_assoc_stringl(&entry, "name", name->data, name->size);

		zend_hash_next_index_insert_new(Z_ARRVAL_P(return_value), &entry);
	}

	wasm_importtype_vec_delete(&imports);
}
