#include "php_wasm.h"
#include <Zend/zend_enum.h>
#include <Zend/zend_exceptions.h>
#include <wasmtime.h>

/* ---- Class entry ---- */

zend_class_entry *wasm_ce_Config;


/* ---- Object lifecycle ---- */

zend_object *php_wasm_config_create_object(zend_class_entry *ce)
{
	php_wasm_config_t *intern = zend_object_alloc(sizeof(php_wasm_config_t), ce);
	intern->config = NULL;
	intern->consumed = false;
	zend_object_std_init(&intern->std, ce);
	object_properties_init(&intern->std, ce);
	return &intern->std;
}

void php_wasm_config_free_obj(zend_object *object)
{
	php_wasm_config_t *intern = php_wasm_config_from_obj(object);
	if (intern->config) {
		wasm_config_delete(intern->config);
		intern->config = NULL;
	}
	zend_object_std_dtor(&intern->std);
}

/* ---- Helper to check consumed state ---- */

static bool php_wasm_config_check_consumed(php_wasm_config_t *intern)
{
	if (intern->consumed) {
		zend_throw_exception(wasm_ce_Exception,
			"Config has already been consumed by an Engine", 0);
		return true;
	}
	return false;
}

/* ---- Methods ---- */

PHP_METHOD(Wasm_Config, __construct)
{
	ZEND_PARSE_PARAMETERS_NONE();

	php_wasm_config_t *intern = php_wasm_config_from_obj(Z_OBJ_P(ZEND_THIS));
	intern->config = wasm_config_new();

	if (!intern->config) {
		zend_throw_exception(wasm_ce_Exception,
			"Failed to create Config", 0);
		RETURN_THROWS();
	}
}

PHP_METHOD(Wasm_Config, setCraneliftOptLevel)
{
	zval *level_zv;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(level_zv, wasm_ce_OptLevel)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_config_t *intern = php_wasm_config_from_obj(Z_OBJ_P(ZEND_THIS));
	if (php_wasm_config_check_consumed(intern)) {
		RETURN_THROWS();
	}

	zval *value_zval = zend_enum_fetch_case_value(Z_OBJ_P(level_zv));
	wasmtime_config_cranelift_opt_level_set(
		intern->config, (wasmtime_opt_level_t)Z_LVAL_P(value_zval));
}

PHP_METHOD(Wasm_Config, setConsumeFuel)
{
	bool enable;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_BOOL(enable)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_config_t *intern = php_wasm_config_from_obj(Z_OBJ_P(ZEND_THIS));
	if (php_wasm_config_check_consumed(intern)) {
		RETURN_THROWS();
	}

	wasmtime_config_consume_fuel_set(intern->config, enable);
}

PHP_METHOD(Wasm_Config, setEpochInterruption)
{
	bool enable;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_BOOL(enable)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_config_t *intern = php_wasm_config_from_obj(Z_OBJ_P(ZEND_THIS));
	if (php_wasm_config_check_consumed(intern)) {
		RETURN_THROWS();
	}

	wasmtime_config_epoch_interruption_set(intern->config, enable);
}

PHP_METHOD(Wasm_Config, setWasmSIMD)
{
	bool enable;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_BOOL(enable)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_config_t *intern = php_wasm_config_from_obj(Z_OBJ_P(ZEND_THIS));
	if (php_wasm_config_check_consumed(intern)) {
		RETURN_THROWS();
	}

	wasmtime_config_wasm_simd_set(intern->config, enable);
}

PHP_METHOD(Wasm_Config, setWasmThreads)
{
	bool enable;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_BOOL(enable)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_config_t *intern = php_wasm_config_from_obj(Z_OBJ_P(ZEND_THIS));
	if (php_wasm_config_check_consumed(intern)) {
		RETURN_THROWS();
	}

	wasmtime_config_wasm_threads_set(intern->config, enable);
}

PHP_METHOD(Wasm_Config, setWasmMemory64)
{
	bool enable;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_BOOL(enable)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_config_t *intern = php_wasm_config_from_obj(Z_OBJ_P(ZEND_THIS));
	if (php_wasm_config_check_consumed(intern)) {
		RETURN_THROWS();
	}

	wasmtime_config_wasm_memory64_set(intern->config, enable);
}
