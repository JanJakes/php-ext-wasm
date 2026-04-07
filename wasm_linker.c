#include "php_wasm.h"
#include <Zend/zend_closures.h>
#include <Zend/zend_exceptions.h>
#include <wasmtime.h>

/* ---- Class entry ---- */

zend_class_entry *wasm_ce_Linker;


/* ---- Host function callback ---- */

static wasm_trap_t *php_wasm_host_callback(
	void *env_ptr,
	wasmtime_caller_t *wasmtime_caller,
	const wasmtime_val_t *args, size_t nargs,
	wasmtime_val_t *results, size_t nresults)
{
	php_wasm_host_func_env_t *env = (php_wasm_host_func_env_t *)env_ptr;

	/* Zero-initialize results to prevent UB from short PHP arrays */
	if (nresults > 0) {
		memset(results, 0, nresults * sizeof(wasmtime_val_t));
	}

	int php_argc = (int)nargs + (env->has_caller ? 1 : 0);
	zval stack_args[8];
	zval *php_args = NULL;
	if (php_argc > 0) {
		if (php_argc <= 8) {
			php_args = stack_args;
			memset(php_args, 0, php_argc * sizeof(zval));
		} else {
			php_args = ecalloc(php_argc, sizeof(zval));
		}
	}
	int arg_offset = 0;

	/* Create temporary Caller object if the callback wants one */
	if (env->has_caller) {
		object_init_ex(&php_args[0], wasm_ce_Caller);
		php_wasm_caller_t *caller_intern = Z_WASM_CALLER_P(&php_args[0]);
		caller_intern->caller = wasmtime_caller;
		caller_intern->valid = true;

		/* Copy the store reference from the Linker's current_store */
		if (env->linker_intern && Z_TYPE(env->linker_intern->current_store) != IS_UNDEF) {
			ZVAL_COPY(&caller_intern->store, &env->linker_intern->current_store);
		}

		arg_offset = 1;
	}

	/* Convert wasmtime args to PHP values */
	zval *store_zv = (env->linker_intern && Z_TYPE(env->linker_intern->current_store) != IS_UNDEF)
		? &env->linker_intern->current_store : NULL;
	for (size_t i = 0; i < nargs; i++) {
		php_wasm_val_to_zval(&args[i], &php_args[arg_offset + i], store_zv);
	}

	/* Call the closure */
	zval retval;
	ZVAL_UNDEF(&retval);
	if (call_user_function(NULL, NULL, &env->closure, &retval, php_argc, php_args) != SUCCESS
		|| EG(exception)) {
		/* PHP exception -> create a WASM trap */
		wasm_trap_t *trap = NULL;
		if (EG(exception)) {
			zval exc_msg;
			zval *msg_prop = zend_read_property(
				zend_ce_exception, EG(exception),
				"message", sizeof("message") - 1, 1, &exc_msg);
			zend_string *msg_str = zval_get_string(msg_prop);
			trap = wasmtime_trap_new(ZSTR_VAL(msg_str), ZSTR_LEN(msg_str));
			zend_string_release(msg_str);
			zend_clear_exception();
		} else {
			const char *err = "Host function call failed";
			trap = wasmtime_trap_new(err, strlen(err));
		}

		if (env->has_caller) {
			php_wasm_caller_t *c = Z_WASM_CALLER_P(&php_args[0]);
			c->valid = false;
			c->caller = NULL;
		}
		for (int i = 0; i < php_argc; i++) {
			zval_ptr_dtor(&php_args[i]);
		}
		if (php_args && php_args != stack_args) {
			efree(php_args);
		}
		zval_ptr_dtor(&retval);
		return trap;
	}

	/* Convert return value to wasmtime results */
	const wasm_valtype_vec_t *result_types = wasm_functype_results(env->functype);
	if (nresults == 1) {
		wasm_valkind_t kind = wasm_valtype_kind(result_types->data[0]);
		if (!php_wasm_zval_to_val(&retval, kind, &results[0])) {
			goto trap_from_exception;
		}
	} else if (nresults > 1) {
		if (Z_TYPE(retval) != IS_ARRAY
			|| zend_hash_num_elements(Z_ARRVAL(retval)) < nresults) {
			const char *msg =
				"Host function must return array with correct number of elements";
			zend_throw_exception(wasm_ce_Exception, msg, 0);
			goto trap_from_exception;
		}
		for (size_t i = 0; i < nresults; i++) {
			zval *elem = zend_hash_index_find(Z_ARRVAL(retval), i);
			wasm_valkind_t kind = wasm_valtype_kind(result_types->data[i]);
			if (!php_wasm_zval_to_val(elem, kind, &results[i])) {
				goto trap_from_exception;
			}
		}
	}

	/* Invalidate the Caller */
	if (env->has_caller) {
		php_wasm_caller_t *c = Z_WASM_CALLER_P(&php_args[0]);
		c->valid = false;
		c->caller = NULL;
	}

	/* Cleanup */
	for (int i = 0; i < php_argc; i++) {
		zval_ptr_dtor(&php_args[i]);
	}
	if (php_args && php_args != stack_args) {
		efree(php_args);
	}
	zval_ptr_dtor(&retval);

	return NULL;

trap_from_exception:
	{
		wasm_trap_t *trap = NULL;
		if (EG(exception)) {
			zval exc_msg;
			zval *msg_prop = zend_read_property(
				zend_ce_exception, EG(exception),
				"message", sizeof("message") - 1, 1, &exc_msg);
			zend_string *msg_str = zval_get_string(msg_prop);
			trap = wasmtime_trap_new(ZSTR_VAL(msg_str), ZSTR_LEN(msg_str));
			zend_string_release(msg_str);
			zend_clear_exception();
		} else {
			const char *err = "Host function result conversion failed";
			trap = wasmtime_trap_new(err, strlen(err));
		}

		if (env->has_caller) {
			php_wasm_caller_t *c = Z_WASM_CALLER_P(&php_args[0]);
			c->valid = false;
			c->caller = NULL;
		}
		for (int i = 0; i < php_argc; i++) {
			zval_ptr_dtor(&php_args[i]);
		}
		if (php_args && php_args != stack_args) {
			efree(php_args);
		}
		zval_ptr_dtor(&retval);
		return trap;
	}
}

static void php_wasm_host_func_env_finalizer(void *env_ptr)
{
	/*
	 * Called by Wasmtime when the linker is destroyed.
	 * PHP zvals are cleaned up in the Linker's free_obj before the linker
	 * is deleted, so we only free the C struct here.
	 */
	free(env_ptr);
}

/* ---- Object lifecycle ---- */

zend_object *php_wasm_linker_create_object(zend_class_entry *ce)
{
	php_wasm_linker_t *intern = zend_object_alloc(sizeof(php_wasm_linker_t), ce);
	intern->linker = NULL;
	ZVAL_UNDEF(&intern->engine);
	ZVAL_UNDEF(&intern->current_store);
	intern->host_funcs = NULL;
	zend_object_std_init(&intern->std, ce);
	object_properties_init(&intern->std, ce);
	return &intern->std;
}

void php_wasm_linker_free_obj(zend_object *object)
{
	php_wasm_linker_t *intern = php_wasm_linker_from_obj(object);

	/* Clean up PHP zvals in host func envs before Wasmtime deletes the linker */
	php_wasm_host_func_env_t *env = intern->host_funcs;
	while (env) {
		zval_ptr_dtor(&env->closure);
		ZVAL_UNDEF(&env->closure);
		if (env->functype) {
			wasm_functype_delete(env->functype);
			env->functype = NULL;
		}
		env->linker_intern = NULL;
		env = env->next;
	}
	intern->host_funcs = NULL;

	if (intern->linker) {
		wasmtime_linker_delete(intern->linker);
		intern->linker = NULL;
	}
	zval_ptr_dtor(&intern->current_store);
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

PHP_METHOD(Wasm_Linker, defineFunc)
{
	zend_string *module_name;
	zend_string *func_name;
	zval *functype_zv;
	zval *closure_zv;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_STR(module_name)
		Z_PARAM_STR(func_name)
		Z_PARAM_OBJECT_OF_CLASS(functype_zv, wasm_ce_FuncType)
		Z_PARAM_OBJECT_OF_CLASS(closure_zv, zend_ce_closure)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_linker_t *intern = php_wasm_linker_from_obj(Z_OBJ_P(ZEND_THIS));
	php_wasm_functype_t *ft_intern = Z_WASM_FUNCTYPE_P(functype_zv);

	/* Allocate env with malloc (freed by Wasmtime's finalizer) */
	php_wasm_host_func_env_t *env = malloc(sizeof(php_wasm_host_func_env_t));
	if (!env) {
		zend_throw_exception(wasm_ce_Exception,
			"Failed to allocate host function environment", 0);
		RETURN_THROWS();
	}

	ZVAL_COPY(&env->closure, closure_zv);
	env->functype = wasm_functype_copy(ft_intern->functype);
	env->has_caller = false;
	env->linker_intern = intern;

	/* Detect if the callback's first parameter has type Wasm\Caller */
	const zend_function *func = zend_get_closure_method_def(Z_OBJ_P(closure_zv));
	if (func->common.num_args > 0) {
		zend_arg_info *first_arg = &func->common.arg_info[0];
		if (ZEND_TYPE_HAS_NAME(first_arg->type)) {
			zend_string *type_name = ZEND_TYPE_NAME(first_arg->type);
			if (zend_string_equals_literal_ci(type_name, "Wasm\\Caller")) {
				env->has_caller = true;
			}
		}
	}

	/* Register with Wasmtime FIRST — env is not yet in our list */
	wasmtime_error_t *error = wasmtime_linker_define_func(
		intern->linker,
		ZSTR_VAL(module_name), ZSTR_LEN(module_name),
		ZSTR_VAL(func_name), ZSTR_LEN(func_name),
		ft_intern->functype,
		php_wasm_host_callback,
		env,
		php_wasm_host_func_env_finalizer);

	if (error) {
		/* Clean up env manually — it was NOT added to the list */
		zval_ptr_dtor(&env->closure);
		wasm_functype_delete(env->functype);
		free(env);

		wasm_message_t msg;
		wasmtime_error_message(error, &msg);
		zend_throw_exception_ex(wasm_ce_Exception, 0, "%.*s", (int)msg.size, msg.data);
		wasm_byte_vec_delete(&msg);
		wasmtime_error_delete(error);
		RETURN_THROWS();
	}

	/* Only add to list AFTER success — avoids double-free on error */
	env->next = intern->host_funcs;
	intern->host_funcs = env;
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

	/*
	 * Store the current store so host callbacks can access it.
	 *
	 * Limitation: current_store always refers to the Store from the most
	 * recent instantiate() call. If the same Linker is used to create
	 * instances with different Stores, host callbacks invoked via an
	 * earlier instance's functions will see the wrong Store reference.
	 * In practice, a Linker is typically paired with a single Store.
	 */
	zval_ptr_dtor(&intern->current_store);
	ZVAL_COPY(&intern->current_store, store_zv);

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
		php_wasm_throw_trap(trap);
		RETURN_THROWS();
	}

	object_init_ex(return_value, wasm_ce_Instance);
	php_wasm_instance_t *inst_intern = Z_WASM_INSTANCE_P(return_value);
	inst_intern->instance = instance;
	ZVAL_COPY(&inst_intern->store, store_zv);
}
