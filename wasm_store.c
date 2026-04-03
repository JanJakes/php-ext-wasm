#include "php_wasm.h"
#include <Zend/zend_exceptions.h>
#include <wasi.h>
#include <wasmtime.h>

/* ---- Class entry ---- */

zend_class_entry *wasm_ce_Store;

/* ---- Object handlers ---- */

static zend_object_handlers wasm_store_handlers;

/* ---- Object lifecycle ---- */

static zend_object *php_wasm_store_create_object(zend_class_entry *ce)
{
	php_wasm_store_t *intern = zend_object_alloc(sizeof(php_wasm_store_t), ce);
	intern->store = NULL;
	ZVAL_UNDEF(&intern->engine);
	zend_object_std_init(&intern->std, ce);
	object_properties_init(&intern->std, ce);
	return &intern->std;
}

static void php_wasm_store_free_obj(zend_object *object)
{
	php_wasm_store_t *intern = php_wasm_store_from_obj(object);
	if (intern->store) {
		wasmtime_store_delete(intern->store);
		intern->store = NULL;
	}
	zval_ptr_dtor(&intern->engine);
	zend_object_std_dtor(&intern->std);
}

/* ---- Helper ---- */

static void php_wasm_store_throw_error(wasmtime_error_t *error)
{
	wasm_message_t msg;
	wasmtime_error_message(error, &msg);
	zend_throw_exception_ex(wasm_ce_Exception, 0, "%.*s", (int)msg.size, msg.data);
	wasm_byte_vec_delete(&msg);
	wasmtime_error_delete(error);
}

/* ---- Methods ---- */

PHP_METHOD(Wasm_Store, __construct)
{
	zval *engine_zv;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(engine_zv, wasm_ce_Engine)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_store_t *intern = php_wasm_store_from_obj(Z_OBJ_P(ZEND_THIS));
	php_wasm_engine_t *engine_intern = Z_WASM_ENGINE_P(engine_zv);

	intern->store = wasmtime_store_new(engine_intern->engine, NULL, NULL);
	if (!intern->store) {
		zend_throw_exception(wasm_ce_Exception,
			"Failed to create Store", 0);
		RETURN_THROWS();
	}

	ZVAL_COPY(&intern->engine, engine_zv);
}

PHP_METHOD(Wasm_Store, setFuel)
{
	zend_long fuel;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(fuel)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_store_t *intern = php_wasm_store_from_obj(Z_OBJ_P(ZEND_THIS));
	wasmtime_context_t *ctx = php_wasm_store_context(intern);

	wasmtime_error_t *error = wasmtime_context_set_fuel(ctx, (uint64_t)fuel);
	if (error) {
		php_wasm_store_throw_error(error);
		RETURN_THROWS();
	}
}

PHP_METHOD(Wasm_Store, getFuel)
{
	ZEND_PARSE_PARAMETERS_NONE();

	php_wasm_store_t *intern = php_wasm_store_from_obj(Z_OBJ_P(ZEND_THIS));
	wasmtime_context_t *ctx = php_wasm_store_context(intern);

	uint64_t fuel;
	wasmtime_error_t *error = wasmtime_context_get_fuel(ctx, &fuel);
	if (error) {
		php_wasm_store_throw_error(error);
		RETURN_THROWS();
	}

	RETURN_LONG((zend_long)fuel);
}

PHP_METHOD(Wasm_Store, setEpochDeadline)
{
	zend_long ticks;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(ticks)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_store_t *intern = php_wasm_store_from_obj(Z_OBJ_P(ZEND_THIS));
	wasmtime_context_t *ctx = php_wasm_store_context(intern);

	wasmtime_context_set_epoch_deadline(ctx, (uint64_t)ticks);
}

PHP_METHOD(Wasm_Store, setLimits)
{
	zend_long memory = -1;
	bool memory_is_null = true;
	zend_long table_elements = -1;
	bool table_elements_is_null = true;
	zend_long instances = -1;
	bool instances_is_null = true;
	zend_long tables = -1;
	bool tables_is_null = true;
	zend_long memories = -1;
	bool memories_is_null = true;

	ZEND_PARSE_PARAMETERS_START(0, 5)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG_OR_NULL(memory, memory_is_null)
		Z_PARAM_LONG_OR_NULL(table_elements, table_elements_is_null)
		Z_PARAM_LONG_OR_NULL(instances, instances_is_null)
		Z_PARAM_LONG_OR_NULL(tables, tables_is_null)
		Z_PARAM_LONG_OR_NULL(memories, memories_is_null)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_store_t *intern = php_wasm_store_from_obj(Z_OBJ_P(ZEND_THIS));

	wasmtime_store_limiter(intern->store,
		memory_is_null ? -1 : (int64_t)memory,
		table_elements_is_null ? -1 : (int64_t)table_elements,
		instances_is_null ? -1 : (int64_t)instances,
		tables_is_null ? -1 : (int64_t)tables,
		memories_is_null ? -1 : (int64_t)memories);
}

PHP_METHOD(Wasm_Store, setWasi)
{
	zval *wasi_zval;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(wasi_zval, wasm_ce_WasiConfig)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_store_t *intern = php_wasm_store_from_obj(Z_OBJ_P(ZEND_THIS));
	php_wasm_wasi_config_t *wasi_intern = Z_WASM_WASI_CONFIG_P(wasi_zval);

	if (wasi_intern->consumed) {
		zend_throw_exception(wasm_ce_Exception,
			"WasiConfig has already been consumed", 0);
		RETURN_THROWS();
	}

	wasmtime_context_t *ctx = php_wasm_store_context(intern);
	wasmtime_error_t *error = wasmtime_context_set_wasi(ctx, wasi_intern->config);

	wasi_intern->consumed = true;
	wasi_intern->config = NULL; /* ownership transferred */

	if (error) {
		php_wasm_store_throw_error(error);
		RETURN_THROWS();
	}
}

/* ---- Arginfo ---- */

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Wasm_Store___construct, 0, 0, 1)
	ZEND_ARG_OBJ_INFO(0, engine, Wasm\\Engine, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Store_setFuel, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, fuel, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Store_getFuel, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Store_setEpochDeadline, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, ticksBeyondCurrent, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Store_setWasi, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, wasi, Wasm\\WasiConfig, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Store_setLimits, 0, 0, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, memory, IS_LONG, 1, "null")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, tableElements, IS_LONG, 1, "null")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, instances, IS_LONG, 1, "null")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, tables, IS_LONG, 1, "null")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, memories, IS_LONG, 1, "null")
ZEND_END_ARG_INFO()

static const zend_function_entry wasm_store_methods[] = {
	PHP_ME(Wasm_Store, __construct, arginfo_class_Wasm_Store___construct, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_Store, setFuel, arginfo_class_Wasm_Store_setFuel, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_Store, getFuel, arginfo_class_Wasm_Store_getFuel, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_Store, setEpochDeadline, arginfo_class_Wasm_Store_setEpochDeadline, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_Store, setWasi, arginfo_class_Wasm_Store_setWasi, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_Store, setLimits, arginfo_class_Wasm_Store_setLimits, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* ---- Registration ---- */

void php_wasm_register_store(void)
{
	zend_class_entry ce;

	INIT_NS_CLASS_ENTRY(ce, "Wasm", "Store", wasm_store_methods);
	wasm_ce_Store = zend_register_internal_class(&ce);
	wasm_ce_Store->ce_flags |= ZEND_ACC_FINAL | ZEND_ACC_NOT_SERIALIZABLE;
	wasm_ce_Store->create_object = php_wasm_store_create_object;
	wasm_ce_Store->default_object_handlers = &wasm_store_handlers;
	memcpy(&wasm_store_handlers, &std_object_handlers, sizeof(zend_object_handlers));
	wasm_store_handlers.offset = XtOffsetOf(php_wasm_store_t, std);
	wasm_store_handlers.free_obj = php_wasm_store_free_obj;
	wasm_store_handlers.clone_obj = NULL;
}
