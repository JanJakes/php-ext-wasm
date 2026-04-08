#include "php_wasm.h"
#include <Zend/zend_exceptions.h>
#include <wasmtime.h>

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
		if (trap) {
			/* Error wrapping a trap — use trap path for proper TrapException */
			wasmtime_error_delete(error);
			php_wasm_throw_trap(trap);
		} else {
			/*
			 * In Wasmtime 43+, host function traps may come back as errors
			 * without a separate trap. Detect by checking for a WASM trace.
			 */
			wasm_frame_vec_t trace;
			wasmtime_error_wasm_trace(error, &trace);
			bool is_trap = trace.size > 0;
			wasm_frame_vec_delete(&trace);

			wasm_message_t msg;
			wasmtime_error_message(error, &msg);
			size_t msg_len = msg.size > 0 && msg.data[msg.size - 1] == '\0'
				? msg.size - 1 : msg.size;
			wasmtime_error_delete(error);

			zend_throw_exception_ex(
				is_trap ? wasm_ce_TrapException : wasm_ce_Exception,
				0, "%.*s", (int)msg_len, msg.data);
			wasm_byte_vec_delete(&msg);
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

	for (size_t i = 0; i < nresults; i++) {
		wasmtime_val_unroot(&wasm_results[i]);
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
