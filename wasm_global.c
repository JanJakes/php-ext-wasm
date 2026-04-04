#include "php_wasm.h"
#include <Zend/zend_exceptions.h>
#include <wasmtime.h>

/* ---- Arginfo ---- */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Global__get, 0, 0, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Global__set, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_Wasm_Global__getType, 0, 0, Wasm\\GlobalType, 0)
ZEND_END_ARG_INFO()

/* ---- Methods ---- */

PHP_METHOD(Wasm_Global_, get)
{
	ZEND_PARSE_PARAMETERS_NONE();

	php_wasm_global_t *intern = php_wasm_global_from_obj(Z_OBJ_P(ZEND_THIS));
	WASM_CHECK_INITIALIZED(intern, store, "Wasm\\Global_");
	php_wasm_store_t *store_intern = Z_WASM_STORE_P(&intern->store);
	wasmtime_context_t *ctx = php_wasm_store_context(store_intern);

	wasmtime_val_t val;
	wasmtime_global_get(ctx, &intern->global, &val);

	php_wasm_val_to_zval(&val, return_value, &intern->store);
}

PHP_METHOD(Wasm_Global_, set)
{
	zval *value;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_global_t *intern = php_wasm_global_from_obj(Z_OBJ_P(ZEND_THIS));
	WASM_CHECK_INITIALIZED(intern, store, "Wasm\\Global_");
	php_wasm_store_t *store_intern = Z_WASM_STORE_P(&intern->store);
	wasmtime_context_t *ctx = php_wasm_store_context(store_intern);

	wasm_globaltype_t *gt = wasmtime_global_type(ctx, &intern->global);
	wasm_mutability_t mut = wasm_globaltype_mutability(gt);

	if (mut == WASM_CONST) {
		wasm_globaltype_delete(gt);
		zend_throw_exception(wasm_ce_Exception, "Cannot set immutable global", 0);
		RETURN_THROWS();
	}

	const wasm_valtype_t *vt = wasm_globaltype_content(gt);
	wasm_valkind_t kind = wasm_valtype_kind(vt);
	wasm_globaltype_delete(gt);

	wasmtime_val_t val;
	if (!php_wasm_zval_to_val(value, kind, &val)) {
		RETURN_THROWS();
	}

	wasmtime_error_t *error = wasmtime_global_set(ctx, &intern->global, &val);
	if (error) {
		wasm_message_t msg;
		wasmtime_error_message(error, &msg);
		zend_throw_exception_ex(wasm_ce_Exception, 0, "%.*s", (int)msg.size, msg.data);
		wasm_byte_vec_delete(&msg);
		wasmtime_error_delete(error);
		RETURN_THROWS();
	}
}

PHP_METHOD(Wasm_Global_, getType)
{
	ZEND_PARSE_PARAMETERS_NONE();

	php_wasm_global_t *intern = php_wasm_global_from_obj(Z_OBJ_P(ZEND_THIS));
	WASM_CHECK_INITIALIZED(intern, store, "Wasm\\Global_");
	php_wasm_store_t *store_intern = Z_WASM_STORE_P(&intern->store);
	wasmtime_context_t *ctx = php_wasm_store_context(store_intern);

	wasm_globaltype_t *gt = wasmtime_global_type(ctx, &intern->global);

	object_init_ex(return_value, wasm_ce_GlobalType);
	php_wasm_globaltype_t *gt_intern = Z_WASM_GLOBALTYPE_P(return_value);
	gt_intern->globaltype = gt;
	gt_intern->owned = true;
}

/* ---- Methods table ---- */

const zend_function_entry wasm_global_methods[] = {
	PHP_ME(Wasm_Global_, get, arginfo_class_Wasm_Global__get, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_Global_, set, arginfo_class_Wasm_Global__set, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_Global_, getType, arginfo_class_Wasm_Global__getType, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
