#include "php_wasm.h"
#include <Zend/zend_exceptions.h>
#include <wasmtime.h>

/* ---- Arginfo ---- */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Func_call, 0, 0, IS_MIXED, 0)
	ZEND_ARG_VARIADIC_TYPE_INFO(0, args, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_Wasm_Func_getType, 0, 0, Wasm\\FuncType, 0)
ZEND_END_ARG_INFO()

/* ---- Methods ---- */

PHP_METHOD(Wasm_Func, call)
{
	zval *args;
	uint32_t argc;

	ZEND_PARSE_PARAMETERS_START(0, -1)
		Z_PARAM_VARIADIC('*', args, argc)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_func_t *intern = php_wasm_func_from_obj(Z_OBJ_P(ZEND_THIS));
	if (UNEXPECTED(!intern->functype)) {
		zend_throw_exception(wasm_ce_Exception,
			"Wasm\\Func object is not properly initialized", 0);
		RETURN_THROWS();
	}
	php_wasm_store_t *store_intern = Z_WASM_STORE_P(&intern->store);
	wasmtime_context_t *ctx = php_wasm_store_context(store_intern);

	const wasm_valtype_vec_t *param_types = wasm_functype_params(intern->functype);
	const wasm_valtype_vec_t *result_types = wasm_functype_results(intern->functype);
	size_t nparams = param_types->size;
	size_t nresults = result_types->size;

	if (argc != nparams) {
		zend_throw_error(zend_ce_argument_count_error,
			"Wasm function expects %zu argument(s), %u given",
			nparams, argc);
		RETURN_THROWS();
	}

	/* Stack-allocate for small counts, heap-allocate for large */
	wasmtime_val_t stack_params[8];
	wasmtime_val_t stack_results[8];
	wasmtime_val_t *wasm_args = nparams <= 8 ? stack_params : emalloc(nparams * sizeof(wasmtime_val_t));
	wasmtime_val_t *wasm_results = nresults <= 8 ? stack_results : emalloc(nresults * sizeof(wasmtime_val_t));

	/* Convert PHP arguments to wasmtime values */
	for (uint32_t i = 0; i < argc; i++) {
		wasm_valkind_t expected = wasm_valtype_kind(param_types->data[i]);
		if (!php_wasm_zval_to_val(&args[i], expected, &wasm_args[i])) {
			if (wasm_args != stack_params) {
				efree(wasm_args);
			}
			if (wasm_results != stack_results) {
				efree(wasm_results);
			}
			RETURN_THROWS();
		}
	}

	/* Call the function */
	wasm_trap_t *trap = NULL;
	wasmtime_error_t *error = wasmtime_func_call(
		ctx, &intern->func, wasm_args, nparams, wasm_results, nresults, &trap);

	if (error) {
		wasm_message_t msg;
		wasmtime_error_message(error, &msg);
		zend_throw_exception_ex(wasm_ce_TrapException, 0, "%.*s", (int)msg.size, msg.data);
		wasm_byte_vec_delete(&msg);
		wasmtime_error_delete(error);
		if (trap) {
			wasm_trap_delete(trap);
		}
		if (wasm_args != stack_params) {
			efree(wasm_args);
		}
		if (wasm_results != stack_results) {
			efree(wasm_results);
		}
		RETURN_THROWS();
	}

	if (trap) {
		php_wasm_throw_trap(trap);
		if (wasm_args != stack_params) {
			efree(wasm_args);
		}
		if (wasm_results != stack_results) {
			efree(wasm_results);
		}
		RETURN_THROWS();
	}

	/* Convert results */
	if (nresults == 0) {
		if (wasm_args != stack_params) {
			efree(wasm_args);
		}
		if (wasm_results != stack_results) {
			efree(wasm_results);
		}
		RETURN_NULL();
	}

	if (nresults == 1) {
		php_wasm_val_to_zval(&wasm_results[0], return_value, &intern->store);
	} else {
		array_init_size(return_value, nresults);
		for (size_t i = 0; i < nresults; i++) {
			zval elem;
			php_wasm_val_to_zval(&wasm_results[i], &elem, &intern->store);
			zend_hash_next_index_insert_new(Z_ARRVAL_P(return_value), &elem);
		}
	}

	if (wasm_args != stack_params) {
		efree(wasm_args);
	}
	if (wasm_results != stack_results) {
		efree(wasm_results);
	}
}

PHP_METHOD(Wasm_Func, getType)
{
	ZEND_PARSE_PARAMETERS_NONE();

	php_wasm_func_t *intern = php_wasm_func_from_obj(Z_OBJ_P(ZEND_THIS));
	if (UNEXPECTED(!intern->functype)) {
		zend_throw_exception(wasm_ce_Exception,
			"Wasm\\Func object is not properly initialized", 0);
		RETURN_THROWS();
	}

	object_init_ex(return_value, wasm_ce_FuncType);
	php_wasm_functype_t *ft_intern = Z_WASM_FUNCTYPE_P(return_value);
	ft_intern->functype = wasm_functype_copy(intern->functype);
}

/* ---- Methods table ---- */

const zend_function_entry wasm_func_methods[] = {
	PHP_ME(Wasm_Func, call, arginfo_class_Wasm_Func_call, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_Func, getType, arginfo_class_Wasm_Func_getType, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
