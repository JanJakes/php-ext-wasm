#include "php_wasm.h"
#include <Zend/zend_closures.h>
#include <Zend/zend_exceptions.h>
#include <wasmtime.h>

/* ---- Class entry ---- */

zend_class_entry *wasm_ce_Linker;

/* ---- Object handlers ---- */

static zend_object_handlers wasm_linker_handlers;

/* ---- Host function callback ---- */

static wasm_trap_t *php_wasm_host_callback(
	void *env_ptr,
	wasmtime_caller_t *wasmtime_caller,
	const wasmtime_val_t *args, size_t nargs,
	wasmtime_val_t *results, size_t nresults)
{
	php_wasm_host_func_env_t *env = (php_wasm_host_func_env_t *)env_ptr;

	int php_argc = (int)nargs + (env->has_caller ? 1 : 0);
	zval *php_args = NULL;
	if (php_argc > 0) {
		php_args = ecalloc(php_argc, sizeof(zval));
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
	for (size_t i = 0; i < nargs; i++) {
		switch (args[i].kind) {
			case WASMTIME_I32:
				ZVAL_LONG(&php_args[arg_offset + i], args[i].of.i32);
				break;
			case WASMTIME_I64:
				ZVAL_LONG(&php_args[arg_offset + i], args[i].of.i64);
				break;
			case WASMTIME_F32:
				ZVAL_DOUBLE(&php_args[arg_offset + i], (double)args[i].of.f32);
				break;
			case WASMTIME_F64:
				ZVAL_DOUBLE(&php_args[arg_offset + i], args[i].of.f64);
				break;
			default:
				ZVAL_NULL(&php_args[arg_offset + i]);
				break;
		}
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
		if (php_args) {
			efree(php_args);
		}
		zval_ptr_dtor(&retval);
		return trap;
	}

	/* Convert return value to wasmtime results */
	const wasm_valtype_vec_t *result_types = wasm_functype_results(env->functype);
	if (nresults == 1) {
		wasm_valkind_t kind = wasm_valtype_kind(result_types->data[0]);
		switch (kind) {
			case WASM_I32:
				results[0].kind = WASMTIME_I32;
				results[0].of.i32 = (int32_t)zval_get_long(&retval);
				break;
			case WASM_I64:
				results[0].kind = WASMTIME_I64;
				results[0].of.i64 = (int64_t)zval_get_long(&retval);
				break;
			case WASM_F32:
				results[0].kind = WASMTIME_F32;
				results[0].of.f32 = (float)zval_get_double(&retval);
				break;
			case WASM_F64:
				results[0].kind = WASMTIME_F64;
				results[0].of.f64 = zval_get_double(&retval);
				break;
			default:
				break;
		}
	} else if (nresults > 1 && Z_TYPE(retval) == IS_ARRAY) {
		HashTable *ht = Z_ARRVAL(retval);
		for (size_t i = 0; i < nresults; i++) {
			zval *elem = zend_hash_index_find(ht, i);
			if (!elem) {
				break;
			}
			wasm_valkind_t kind = wasm_valtype_kind(result_types->data[i]);
			switch (kind) {
				case WASM_I32:
					results[i].kind = WASMTIME_I32;
					results[i].of.i32 = (int32_t)zval_get_long(elem);
					break;
				case WASM_I64:
					results[i].kind = WASMTIME_I64;
					results[i].of.i64 = (int64_t)zval_get_long(elem);
					break;
				case WASM_F32:
					results[i].kind = WASMTIME_F32;
					results[i].of.f32 = (float)zval_get_double(elem);
					break;
				case WASM_F64:
					results[i].kind = WASMTIME_F64;
					results[i].of.f64 = zval_get_double(elem);
					break;
				default:
					break;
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
	if (php_args) {
		efree(php_args);
	}
	zval_ptr_dtor(&retval);

	return NULL;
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

static zend_object *php_wasm_linker_create_object(zend_class_entry *ce)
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

static void php_wasm_linker_free_obj(zend_object *object)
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

	/* Link into the Linker's list for PHP zval cleanup */
	env->next = intern->host_funcs;
	intern->host_funcs = env;

	/* Register with Wasmtime */
	wasmtime_error_t *error = wasmtime_linker_define_func(
		intern->linker,
		ZSTR_VAL(module_name), ZSTR_LEN(module_name),
		ZSTR_VAL(func_name), ZSTR_LEN(func_name),
		ft_intern->functype,
		php_wasm_host_callback,
		env,
		php_wasm_host_func_env_finalizer);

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

/* ---- Arginfo ---- */

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Wasm_Linker___construct, 0, 0, 1)
	ZEND_ARG_OBJ_INFO(0, engine, Wasm\\Engine, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Linker_defineWasi, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Linker_defineFunc, 0, 4, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, module, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, type, Wasm\\FuncType, 0)
	ZEND_ARG_OBJ_INFO(0, callback, Closure, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_Wasm_Linker_instantiate, 0, 2, Wasm\\Instance, 0)
	ZEND_ARG_OBJ_INFO(0, store, Wasm\\Store, 0)
	ZEND_ARG_OBJ_INFO(0, module, Wasm\\Module, 0)
ZEND_END_ARG_INFO()

static const zend_function_entry wasm_linker_methods[] = {
	PHP_ME(Wasm_Linker, __construct, arginfo_class_Wasm_Linker___construct, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_Linker, defineWasi, arginfo_class_Wasm_Linker_defineWasi, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_Linker, defineFunc, arginfo_class_Wasm_Linker_defineFunc, ZEND_ACC_PUBLIC)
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
