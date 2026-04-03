#include "php_wasm.h"
#include <Zend/zend_exceptions.h>
#include <wasmtime.h>

/* ---- Class entry ---- */

zend_class_entry *wasm_ce_Engine;

/* ---- Object handlers ---- */

static zend_object_handlers wasm_engine_handlers;

/* ---- Object lifecycle ---- */

static zend_object *php_wasm_engine_create_object(zend_class_entry *ce)
{
	php_wasm_engine_t *intern = zend_object_alloc(sizeof(php_wasm_engine_t), ce);
	intern->engine = NULL;
	zend_object_std_init(&intern->std, ce);
	object_properties_init(&intern->std, ce);
	return &intern->std;
}

static void php_wasm_engine_free_obj(zend_object *object)
{
	php_wasm_engine_t *intern = php_wasm_engine_from_obj(object);
	if (intern->engine) {
		wasm_engine_delete(intern->engine);
		intern->engine = NULL;
	}
	zend_object_std_dtor(&intern->std);
}

/* ---- Methods ---- */

PHP_METHOD(Wasm_Engine, __construct)
{
	zval *config_zv = NULL;

	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config_zv, wasm_ce_Config)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_engine_t *intern = php_wasm_engine_from_obj(Z_OBJ_P(ZEND_THIS));

	if (config_zv) {
		php_wasm_config_t *config_intern = Z_WASM_CONFIG_P(config_zv);
		if (config_intern->consumed) {
			zend_throw_exception(wasm_ce_Exception,
				"Config has already been consumed by an Engine", 0);
			RETURN_THROWS();
		}
		intern->engine = wasm_engine_new_with_config(config_intern->config);
		config_intern->config = NULL;
		config_intern->consumed = true;
	} else {
		intern->engine = wasm_engine_new();
	}

	if (!intern->engine) {
		zend_throw_exception(wasm_ce_Exception,
			"Failed to create Engine", 0);
		RETURN_THROWS();
	}
}

PHP_METHOD(Wasm_Engine, incrementEpoch)
{
	ZEND_PARSE_PARAMETERS_NONE();

	php_wasm_engine_t *intern = php_wasm_engine_from_obj(Z_OBJ_P(ZEND_THIS));
	wasmtime_engine_increment_epoch(intern->engine);
}

/* ---- Arginfo ---- */

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Wasm_Engine___construct, 0, 0, 0)
	ZEND_ARG_OBJ_INFO_WITH_DEFAULT_VALUE(0, config, Wasm\\Config, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Engine_incrementEpoch, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

static const zend_function_entry wasm_engine_methods[] = {
	PHP_ME(Wasm_Engine, __construct, arginfo_class_Wasm_Engine___construct, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_Engine, incrementEpoch, arginfo_class_Wasm_Engine_incrementEpoch, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* ---- Registration ---- */

void php_wasm_register_engine(void)
{
	zend_class_entry ce;

	INIT_NS_CLASS_ENTRY(ce, "Wasm", "Engine", wasm_engine_methods);
	wasm_ce_Engine = zend_register_internal_class(&ce);
	wasm_ce_Engine->ce_flags |= ZEND_ACC_FINAL | ZEND_ACC_NOT_SERIALIZABLE;
	wasm_ce_Engine->create_object = php_wasm_engine_create_object;
	wasm_ce_Engine->default_object_handlers = &wasm_engine_handlers;
	memcpy(&wasm_engine_handlers, &std_object_handlers, sizeof(zend_object_handlers));
	wasm_engine_handlers.offset = XtOffsetOf(php_wasm_engine_t, std);
	wasm_engine_handlers.free_obj = php_wasm_engine_free_obj;
	wasm_engine_handlers.clone_obj = NULL;
}
