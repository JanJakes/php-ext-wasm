#include "php_wasm.h"
#include <Zend/zend_enum.h>
#include <Zend/zend_exceptions.h>
#include <wasmtime.h>

/* ---- Class entry ---- */

zend_class_entry *wasm_ce_Config;

/* ---- Object handlers ---- */

static zend_object_handlers wasm_config_handlers;

/* ---- Object lifecycle ---- */

static zend_object *php_wasm_config_create_object(zend_class_entry *ce)
{
	php_wasm_config_t *intern = zend_object_alloc(sizeof(php_wasm_config_t), ce);
	intern->config = NULL;
	intern->consumed = false;
	zend_object_std_init(&intern->std, ce);
	object_properties_init(&intern->std, ce);
	return &intern->std;
}

static void php_wasm_config_free_obj(zend_object *object)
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

/* ---- Arginfo ---- */

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Wasm_Config___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Config_setCraneliftOptLevel, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, level, Wasm\\OptLevel, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Config_setConsumeFuel, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, enable, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Config_setEpochInterruption, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, enable, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Config_setWasmSIMD, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, enable, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Config_setWasmThreads, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, enable, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Config_setWasmMemory64, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, enable, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

static const zend_function_entry wasm_config_methods[] = {
	PHP_ME(Wasm_Config, __construct, arginfo_class_Wasm_Config___construct, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_Config, setCraneliftOptLevel, arginfo_class_Wasm_Config_setCraneliftOptLevel, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_Config, setConsumeFuel, arginfo_class_Wasm_Config_setConsumeFuel, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_Config, setEpochInterruption, arginfo_class_Wasm_Config_setEpochInterruption, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_Config, setWasmSIMD, arginfo_class_Wasm_Config_setWasmSIMD, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_Config, setWasmThreads, arginfo_class_Wasm_Config_setWasmThreads, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_Config, setWasmMemory64, arginfo_class_Wasm_Config_setWasmMemory64, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* ---- Registration ---- */

void php_wasm_register_config(void)
{
	zend_class_entry ce;

	INIT_NS_CLASS_ENTRY(ce, "Wasm", "Config", wasm_config_methods);
	wasm_ce_Config = zend_register_internal_class(&ce);
	wasm_ce_Config->ce_flags |= ZEND_ACC_FINAL | ZEND_ACC_NOT_SERIALIZABLE;
	wasm_ce_Config->create_object = php_wasm_config_create_object;
	wasm_ce_Config->default_object_handlers = &wasm_config_handlers;
	memcpy(&wasm_config_handlers, &std_object_handlers, sizeof(zend_object_handlers));
	wasm_config_handlers.offset = XtOffsetOf(php_wasm_config_t, std);
	wasm_config_handlers.free_obj = php_wasm_config_free_obj;
	wasm_config_handlers.clone_obj = NULL;
}
