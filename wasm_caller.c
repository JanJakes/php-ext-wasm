#include "php_wasm.h"
#include <Zend/zend_exceptions.h>
#include <wasmtime.h>

/* ---- Class entry ---- */

zend_class_entry *wasm_ce_Caller;


/* ---- Object lifecycle ---- */

zend_object *php_wasm_caller_create_object(zend_class_entry *ce)
{
	php_wasm_caller_t *intern = zend_object_alloc(sizeof(php_wasm_caller_t), ce);
	intern->caller = NULL;
	intern->valid = false;
	ZVAL_UNDEF(&intern->store);
	zend_object_std_init(&intern->std, ce);
	object_properties_init(&intern->std, ce);
	return &intern->std;
}

void php_wasm_caller_free_obj(zend_object *object)
{
	php_wasm_caller_t *intern = php_wasm_caller_from_obj(object);
	intern->caller = NULL;
	intern->valid = false;
	zval_ptr_dtor(&intern->store);
	zend_object_std_dtor(&intern->std);
}

/* ---- Methods ---- */

PHP_METHOD(Wasm_Caller, getExport)
{
	zend_string *name;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_caller_t *intern = php_wasm_caller_from_obj(Z_OBJ_P(ZEND_THIS));

	if (!intern->valid) {
		zend_throw_exception(wasm_ce_Exception,
			"Caller is no longer valid outside of its host function", 0);
		RETURN_THROWS();
	}

	wasmtime_extern_t item;
	bool found = wasmtime_caller_export_get(
		intern->caller, ZSTR_VAL(name), ZSTR_LEN(name), &item);

	if (!found) {
		RETURN_NULL();
	}

	wasmtime_context_t *ctx = wasmtime_caller_context(intern->caller);

	switch (item.kind) {
		case WASMTIME_EXTERN_FUNC: {
			object_init_ex(return_value, wasm_ce_Func);
			php_wasm_func_t *func_intern = Z_WASM_FUNC_P(return_value);
			func_intern->func = item.of.func;
			ZVAL_COPY(&func_intern->store, &intern->store);
			func_intern->functype = wasmtime_func_type(ctx, &func_intern->func);
			break;
		}

		case WASMTIME_EXTERN_MEMORY: {
			object_init_ex(return_value, wasm_ce_Memory);
			php_wasm_memory_t *mem_intern = Z_WASM_MEMORY_P(return_value);
			mem_intern->memory = item.of.memory;
			ZVAL_COPY(&mem_intern->store, &intern->store);
			break;
		}

		case WASMTIME_EXTERN_TABLE: {
			object_init_ex(return_value, wasm_ce_Table);
			php_wasm_table_t *table_intern = Z_WASM_TABLE_P(return_value);
			table_intern->table = item.of.table;
			ZVAL_COPY(&table_intern->store, &intern->store);
			break;
		}

		case WASMTIME_EXTERN_GLOBAL: {
			object_init_ex(return_value, wasm_ce_Global);
			php_wasm_global_t *global_intern = Z_WASM_GLOBAL_P(return_value);
			global_intern->global = item.of.global;
			ZVAL_COPY(&global_intern->store, &intern->store);
			break;
		}

		default:
			RETURN_NULL();
	}
}
