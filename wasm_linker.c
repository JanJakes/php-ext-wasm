#include "php_wasm.h"
#include <Zend/zend_exceptions.h>
#include <wasmtime.h>

/* ---- Class entry ---- */

zend_class_entry *wasm_ce_Linker;

/* ---- Object handlers ---- */

static zend_object_handlers wasm_linker_handlers;

/* ---- Object lifecycle ---- */

static zend_object *php_wasm_linker_create_object(zend_class_entry *ce)
{
	php_wasm_linker_t *intern = zend_object_alloc(sizeof(php_wasm_linker_t), ce);
	intern->linker = NULL;
	ZVAL_UNDEF(&intern->engine);
	zend_object_std_init(&intern->std, ce);
	object_properties_init(&intern->std, ce);
	return &intern->std;
}

static void php_wasm_linker_free_obj(zend_object *object)
{
	php_wasm_linker_t *intern = php_wasm_linker_from_obj(object);
	if (intern->linker) {
		wasmtime_linker_delete(intern->linker);
		intern->linker = NULL;
	}
	zval_ptr_dtor(&intern->engine);
	zend_object_std_dtor(&intern->std);
}

/* ---- Methods ---- */

PHP_METHOD(Wasm_Linker, __construct)
{
	zval *engine_zv;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(engine_zv, wasm_ce_Engine)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_linker_t *intern = php_wasm_linker_from_obj(Z_OBJ_P(ZEND_THIS));
	php_wasm_engine_t *engine_intern = Z_WASM_ENGINE_P(engine_zv);

	intern->linker = wasmtime_linker_new(engine_intern->engine);
	if (!intern->linker) {
		zend_throw_exception(wasm_ce_Exception,
			"Failed to create Linker", 0);
		RETURN_THROWS();
	}

	ZVAL_COPY(&intern->engine, engine_zv);
}

PHP_METHOD(Wasm_Linker, defineWasi)
{
	ZEND_PARSE_PARAMETERS_NONE();

	php_wasm_linker_t *intern = php_wasm_linker_from_obj(Z_OBJ_P(ZEND_THIS));

	wasmtime_error_t *error = wasmtime_linker_define_wasi(intern->linker);
	if (error) {
		wasm_message_t msg;
		wasmtime_error_message(error, &msg);
		zend_throw_exception_ex(wasm_ce_Exception, 0, "%.*s", (int)msg.size, msg.data);
		wasm_byte_vec_delete(&msg);
		wasmtime_error_delete(error);
		RETURN_THROWS();
	}
}

PHP_METHOD(Wasm_Linker, instantiate)
{
	zval *store_zv;
	zval *module_zv;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(store_zv, wasm_ce_Store)
		Z_PARAM_OBJECT_OF_CLASS(module_zv, wasm_ce_Module)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_linker_t *intern = php_wasm_linker_from_obj(Z_OBJ_P(ZEND_THIS));
	php_wasm_store_t *store_intern = Z_WASM_STORE_P(store_zv);
	php_wasm_module_t *module_intern = Z_WASM_MODULE_P(module_zv);

	wasmtime_context_t *ctx = php_wasm_store_context(store_intern);
	wasmtime_instance_t instance;
	wasm_trap_t *trap = NULL;

	wasmtime_error_t *error = wasmtime_linker_instantiate(
		intern->linker, ctx, module_intern->module, &instance, &trap);

	if (error) {
		wasm_message_t msg;
		wasmtime_error_message(error, &msg);
		zend_throw_exception_ex(wasm_ce_LinkException, 0, "%.*s", (int)msg.size, msg.data);
		wasm_byte_vec_delete(&msg);
		wasmtime_error_delete(error);
		if (trap) {
			wasm_trap_delete(trap);
		}
		RETURN_THROWS();
	}
	if (trap) {
		wasm_message_t msg;
		wasm_trap_message(trap, &msg);
		zend_throw_exception_ex(wasm_ce_TrapException, 0, "%.*s", (int)msg.size, msg.data);
		wasm_byte_vec_delete(&msg);
		wasm_trap_delete(trap);
		RETURN_THROWS();
	}

	object_init_ex(return_value, wasm_ce_Instance);
	php_wasm_instance_t *inst_intern = Z_WASM_INSTANCE_P(return_value);
	inst_intern->instance = instance;
	ZVAL_COPY(&inst_intern->store, store_zv);
}

/* ---- Arginfo ---- */

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Wasm_Linker___construct, 0, 0, 1)
	ZEND_ARG_OBJ_INFO(0, engine, Wasm\\Engine, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Linker_defineWasi, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_Wasm_Linker_instantiate, 0, 2, Wasm\\Instance, 0)
	ZEND_ARG_OBJ_INFO(0, store, Wasm\\Store, 0)
	ZEND_ARG_OBJ_INFO(0, module, Wasm\\Module, 0)
ZEND_END_ARG_INFO()

static const zend_function_entry wasm_linker_methods[] = {
	PHP_ME(Wasm_Linker, __construct, arginfo_class_Wasm_Linker___construct, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_Linker, defineWasi, arginfo_class_Wasm_Linker_defineWasi, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_Linker, instantiate, arginfo_class_Wasm_Linker_instantiate, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* ---- Registration ---- */

void php_wasm_register_linker(void)
{
	zend_class_entry ce;

	INIT_NS_CLASS_ENTRY(ce, "Wasm", "Linker", wasm_linker_methods);
	wasm_ce_Linker = zend_register_internal_class(&ce);
	wasm_ce_Linker->ce_flags |= ZEND_ACC_FINAL | ZEND_ACC_NOT_SERIALIZABLE;
	wasm_ce_Linker->create_object = php_wasm_linker_create_object;
	wasm_ce_Linker->default_object_handlers = &wasm_linker_handlers;
	memcpy(&wasm_linker_handlers, &std_object_handlers, sizeof(zend_object_handlers));
	wasm_linker_handlers.offset = XtOffsetOf(php_wasm_linker_t, std);
	wasm_linker_handlers.free_obj = php_wasm_linker_free_obj;
	wasm_linker_handlers.clone_obj = NULL;
}
