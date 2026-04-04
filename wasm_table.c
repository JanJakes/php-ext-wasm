#include "php_wasm.h"
#include <Zend/zend_exceptions.h>
#include <wasmtime.h>

/* ---- Arginfo ---- */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Table_get, 0, 1, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, index, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Table_set, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, index, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Table_size, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Table_grow, 0, 2, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, delta, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, init, IS_MIXED, 0)
ZEND_END_ARG_INFO()

/* ---- Helpers ---- */

static wasm_valkind_t php_wasm_table_element_kind(wasmtime_context_t *ctx, const wasmtime_table_t *table)
{
	wasm_tabletype_t *tt = wasmtime_table_type(ctx, table);
	const wasm_valtype_t *vt = wasm_tabletype_element(tt);
	wasm_valkind_t kind = wasm_valtype_kind(vt);
	wasm_tabletype_delete(tt);
	return kind;
}

/* ---- Methods ---- */

PHP_METHOD(Wasm_Table, get)
{
	zend_long index;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(index)
	ZEND_PARSE_PARAMETERS_END();

	if (index < 0) {
		zend_throw_exception(wasm_ce_Exception, "Table index out of bounds", 0);
		RETURN_THROWS();
	}

	php_wasm_table_t *intern = php_wasm_table_from_obj(Z_OBJ_P(ZEND_THIS));
	WASM_CHECK_INITIALIZED(intern, store, "Wasm\\Table");
	php_wasm_store_t *store_intern = Z_WASM_STORE_P(&intern->store);
	wasmtime_context_t *ctx = php_wasm_store_context(store_intern);

	wasmtime_val_t val;
	bool ok = wasmtime_table_get(ctx, &intern->table, (uint32_t)index, &val);

	if (!ok) {
		zend_throw_exception(wasm_ce_Exception, "Table index out of bounds", 0);
		RETURN_THROWS();
	}

	php_wasm_val_to_zval(&val, return_value, &intern->store);
}

PHP_METHOD(Wasm_Table, set)
{
	zend_long index;
	zval *value;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(index)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();

	if (index < 0) {
		zend_throw_exception(wasm_ce_Exception, "Table index out of bounds", 0);
		RETURN_THROWS();
	}

	php_wasm_table_t *intern = php_wasm_table_from_obj(Z_OBJ_P(ZEND_THIS));
	WASM_CHECK_INITIALIZED(intern, store, "Wasm\\Table");
	php_wasm_store_t *store_intern = Z_WASM_STORE_P(&intern->store);
	wasmtime_context_t *ctx = php_wasm_store_context(store_intern);

	wasm_valkind_t kind = php_wasm_table_element_kind(ctx, &intern->table);

	wasmtime_val_t val;
	if (!php_wasm_zval_to_val(value, kind, &val)) {
		RETURN_THROWS();
	}

	wasmtime_error_t *error = wasmtime_table_set(ctx, &intern->table, (uint32_t)index, &val);
	if (error) {
		wasm_message_t msg;
		wasmtime_error_message(error, &msg);
		zend_throw_exception_ex(wasm_ce_Exception, 0, "%.*s", (int)msg.size, msg.data);
		wasm_byte_vec_delete(&msg);
		wasmtime_error_delete(error);
		RETURN_THROWS();
	}
}

PHP_METHOD(Wasm_Table, size)
{
	ZEND_PARSE_PARAMETERS_NONE();

	php_wasm_table_t *intern = php_wasm_table_from_obj(Z_OBJ_P(ZEND_THIS));
	WASM_CHECK_INITIALIZED(intern, store, "Wasm\\Table");
	php_wasm_store_t *store_intern = Z_WASM_STORE_P(&intern->store);
	wasmtime_context_t *ctx = php_wasm_store_context(store_intern);

	RETURN_LONG((zend_long)wasmtime_table_size(ctx, &intern->table));
}

PHP_METHOD(Wasm_Table, grow)
{
	zend_long delta;
	zval *init;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(delta)
		Z_PARAM_ZVAL(init)
	ZEND_PARSE_PARAMETERS_END();

	if (delta < 0) {
		zend_throw_exception(wasm_ce_Exception, "Delta must not be negative", 0);
		RETURN_THROWS();
	}

	php_wasm_table_t *intern = php_wasm_table_from_obj(Z_OBJ_P(ZEND_THIS));
	WASM_CHECK_INITIALIZED(intern, store, "Wasm\\Table");
	php_wasm_store_t *store_intern = Z_WASM_STORE_P(&intern->store);
	wasmtime_context_t *ctx = php_wasm_store_context(store_intern);

	wasm_valkind_t kind = php_wasm_table_element_kind(ctx, &intern->table);

	wasmtime_val_t init_val;
	if (!php_wasm_zval_to_val(init, kind, &init_val)) {
		RETURN_THROWS();
	}

	uint64_t prev_size;
	wasmtime_error_t *error = wasmtime_table_grow(ctx, &intern->table, (uint64_t)delta, &init_val, &prev_size);

	if (error) {
		wasm_message_t msg;
		wasmtime_error_message(error, &msg);
		zend_throw_exception_ex(wasm_ce_Exception, 0, "%.*s", (int)msg.size, msg.data);
		wasm_byte_vec_delete(&msg);
		wasmtime_error_delete(error);
		RETURN_THROWS();
	}

	RETURN_LONG((zend_long)prev_size);
}

/* ---- Methods table ---- */

const zend_function_entry wasm_table_methods[] = {
	PHP_ME(Wasm_Table, get, arginfo_class_Wasm_Table_get, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_Table, set, arginfo_class_Wasm_Table_set, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_Table, size, arginfo_class_Wasm_Table_size, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_Table, grow, arginfo_class_Wasm_Table_grow, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
