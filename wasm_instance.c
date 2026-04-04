#include "php_wasm.h"
#include <Zend/zend_exceptions.h>
#include <wasmtime.h>

/* ======================================================================
 * Export classes: Func, Memory, Table, Global_
 *
 * Object lifecycle only; methods are in wasm_func.c, wasm_memory.c,
 * wasm_table.c, wasm_global.c.
 * ====================================================================== */

/* ---- Func ---- */

zend_class_entry *wasm_ce_Func;

zend_object *php_wasm_func_create_object(zend_class_entry *ce)
{
	php_wasm_func_t *intern = zend_object_alloc(sizeof(php_wasm_func_t), ce);
	memset(&intern->func, 0, sizeof(wasmtime_func_t));
	intern->functype = NULL;
	ZVAL_UNDEF(&intern->store);
	zend_object_std_init(&intern->std, ce);
	object_properties_init(&intern->std, ce);
	return &intern->std;
}

void php_wasm_func_free_obj(zend_object *object)
{
	php_wasm_func_t *intern = php_wasm_func_from_obj(object);
	if (intern->functype) {
		wasm_functype_delete(intern->functype);
		intern->functype = NULL;
	}
	zval_ptr_dtor(&intern->store);
	zend_object_std_dtor(&intern->std);
}

/* ---- Memory ---- */

zend_class_entry *wasm_ce_Memory;

zend_object *php_wasm_memory_create_object(zend_class_entry *ce)
{
	php_wasm_memory_t *intern = zend_object_alloc(sizeof(php_wasm_memory_t), ce);
	memset(&intern->memory, 0, sizeof(wasmtime_memory_t));
	ZVAL_UNDEF(&intern->store);
	zend_object_std_init(&intern->std, ce);
	object_properties_init(&intern->std, ce);
	return &intern->std;
}

void php_wasm_memory_free_obj(zend_object *object)
{
	php_wasm_memory_t *intern = php_wasm_memory_from_obj(object);
	zval_ptr_dtor(&intern->store);
	zend_object_std_dtor(&intern->std);
}

/* ---- Table ---- */

zend_class_entry *wasm_ce_Table;

zend_object *php_wasm_table_create_object(zend_class_entry *ce)
{
	php_wasm_table_t *intern = zend_object_alloc(sizeof(php_wasm_table_t), ce);
	memset(&intern->table, 0, sizeof(wasmtime_table_t));
	ZVAL_UNDEF(&intern->store);
	zend_object_std_init(&intern->std, ce);
	object_properties_init(&intern->std, ce);
	return &intern->std;
}

void php_wasm_table_free_obj(zend_object *object)
{
	php_wasm_table_t *intern = php_wasm_table_from_obj(object);
	zval_ptr_dtor(&intern->store);
	zend_object_std_dtor(&intern->std);
}

/* ---- Global_ ---- */

zend_class_entry *wasm_ce_Global;

zend_object *php_wasm_global_create_object(zend_class_entry *ce)
{
	php_wasm_global_t *intern = zend_object_alloc(sizeof(php_wasm_global_t), ce);
	memset(&intern->global, 0, sizeof(wasmtime_global_t));
	ZVAL_UNDEF(&intern->store);
	zend_object_std_init(&intern->std, ce);
	object_properties_init(&intern->std, ce);
	return &intern->std;
}

void php_wasm_global_free_obj(zend_object *object)
{
	php_wasm_global_t *intern = php_wasm_global_from_obj(object);
	zval_ptr_dtor(&intern->store);
	zend_object_std_dtor(&intern->std);
}

/* ======================================================================
 * Instance class
 * ====================================================================== */

zend_class_entry *wasm_ce_Instance;

zend_object *php_wasm_instance_create_object(zend_class_entry *ce)
{
	php_wasm_instance_t *intern = zend_object_alloc(sizeof(php_wasm_instance_t), ce);
	memset(&intern->instance, 0, sizeof(wasmtime_instance_t));
	ZVAL_UNDEF(&intern->store);
	zend_object_std_init(&intern->std, ce);
	object_properties_init(&intern->std, ce);
	return &intern->std;
}

void php_wasm_instance_free_obj(zend_object *object)
{
	php_wasm_instance_t *intern = php_wasm_instance_from_obj(object);
	zval_ptr_dtor(&intern->store);
	zend_object_std_dtor(&intern->std);
}

/* ---- Methods ---- */

PHP_METHOD(Wasm_Instance, getFunc)
{
	zend_string *name;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_instance_t *intern = php_wasm_instance_from_obj(Z_OBJ_P(ZEND_THIS));
	WASM_CHECK_INITIALIZED(intern, store, "Wasm\\Instance");
	wasmtime_context_t *ctx = php_wasm_store_context(Z_WASM_STORE_P(&intern->store));

	wasmtime_extern_t item;
	bool found = wasmtime_instance_export_get(
		ctx, &intern->instance, ZSTR_VAL(name), ZSTR_LEN(name), &item);

	if (!found || item.kind != WASMTIME_EXTERN_FUNC) {
		RETURN_NULL();
	}

	object_init_ex(return_value, wasm_ce_Func);
	php_wasm_func_t *func_intern = Z_WASM_FUNC_P(return_value);
	func_intern->func = item.of.func;
	ZVAL_COPY(&func_intern->store, &intern->store);
	func_intern->functype = wasmtime_func_type(ctx, &func_intern->func);
}

PHP_METHOD(Wasm_Instance, getMemory)
{
	zend_string *name;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_instance_t *intern = php_wasm_instance_from_obj(Z_OBJ_P(ZEND_THIS));
	WASM_CHECK_INITIALIZED(intern, store, "Wasm\\Instance");
	wasmtime_context_t *ctx = php_wasm_store_context(Z_WASM_STORE_P(&intern->store));

	wasmtime_extern_t item;
	bool found = wasmtime_instance_export_get(
		ctx, &intern->instance, ZSTR_VAL(name), ZSTR_LEN(name), &item);

	if (!found || item.kind != WASMTIME_EXTERN_MEMORY) {
		RETURN_NULL();
	}

	object_init_ex(return_value, wasm_ce_Memory);
	php_wasm_memory_t *mem_intern = Z_WASM_MEMORY_P(return_value);
	mem_intern->memory = item.of.memory;
	ZVAL_COPY(&mem_intern->store, &intern->store);
}

PHP_METHOD(Wasm_Instance, getTable)
{
	zend_string *name;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_instance_t *intern = php_wasm_instance_from_obj(Z_OBJ_P(ZEND_THIS));
	WASM_CHECK_INITIALIZED(intern, store, "Wasm\\Instance");
	wasmtime_context_t *ctx = php_wasm_store_context(Z_WASM_STORE_P(&intern->store));

	wasmtime_extern_t item;
	bool found = wasmtime_instance_export_get(
		ctx, &intern->instance, ZSTR_VAL(name), ZSTR_LEN(name), &item);

	if (!found || item.kind != WASMTIME_EXTERN_TABLE) {
		RETURN_NULL();
	}

	object_init_ex(return_value, wasm_ce_Table);
	php_wasm_table_t *table_intern = Z_WASM_TABLE_P(return_value);
	table_intern->table = item.of.table;
	ZVAL_COPY(&table_intern->store, &intern->store);
}

PHP_METHOD(Wasm_Instance, getGlobal)
{
	zend_string *name;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_instance_t *intern = php_wasm_instance_from_obj(Z_OBJ_P(ZEND_THIS));
	WASM_CHECK_INITIALIZED(intern, store, "Wasm\\Instance");
	wasmtime_context_t *ctx = php_wasm_store_context(Z_WASM_STORE_P(&intern->store));

	wasmtime_extern_t item;
	bool found = wasmtime_instance_export_get(
		ctx, &intern->instance, ZSTR_VAL(name), ZSTR_LEN(name), &item);

	if (!found || item.kind != WASMTIME_EXTERN_GLOBAL) {
		RETURN_NULL();
	}

	object_init_ex(return_value, wasm_ce_Global);
	php_wasm_global_t *global_intern = Z_WASM_GLOBAL_P(return_value);
	global_intern->global = item.of.global;
	ZVAL_COPY(&global_intern->store, &intern->store);
}
