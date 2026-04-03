#include "php_wasm.h"
#include <Zend/zend_enum.h>
#include <Zend/zend_exceptions.h>
#include <wasi.h>

/* ---- Class entry ---- */

zend_class_entry *wasm_ce_WasiConfig;

/* ---- Object handlers ---- */

static zend_object_handlers wasm_wasi_config_handlers;

/* ---- Object lifecycle ---- */

static zend_object *php_wasm_wasi_config_create_object(zend_class_entry *ce)
{
	php_wasm_wasi_config_t *intern = zend_object_alloc(sizeof(php_wasm_wasi_config_t), ce);
	intern->config = NULL;
	intern->consumed = false;
	zend_object_std_init(&intern->std, ce);
	object_properties_init(&intern->std, ce);
	return &intern->std;
}

static void php_wasm_wasi_config_free_obj(zend_object *object)
{
	php_wasm_wasi_config_t *intern = php_wasm_wasi_config_from_obj(object);
	if (intern->config && !intern->consumed) {
		wasi_config_delete(intern->config);
		intern->config = NULL;
	}
	zend_object_std_dtor(&intern->std);
}

/* ---- Helper to check consumed state ---- */

static bool php_wasm_wasi_config_check_consumed(php_wasm_wasi_config_t *intern)
{
	if (intern->consumed) {
		zend_throw_exception(wasm_ce_Exception,
			"WasiConfig has already been consumed", 0);
		return true;
	}
	return false;
}

/* ---- Methods ---- */

PHP_METHOD(Wasm_WasiConfig, __construct)
{
	ZEND_PARSE_PARAMETERS_NONE();

	php_wasm_wasi_config_t *intern = php_wasm_wasi_config_from_obj(Z_OBJ_P(ZEND_THIS));
	intern->config = wasi_config_new();

	if (!intern->config) {
		zend_throw_exception(wasm_ce_Exception,
			"Failed to create WasiConfig", 0);
		RETURN_THROWS();
	}
}

PHP_METHOD(Wasm_WasiConfig, setArgv)
{
	zval *args_zval;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ARRAY(args_zval)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_wasi_config_t *intern = php_wasm_wasi_config_from_obj(Z_OBJ_P(ZEND_THIS));
	if (php_wasm_wasi_config_check_consumed(intern)) {
		RETURN_THROWS();
	}

	size_t argc = zend_hash_num_elements(Z_ARRVAL_P(args_zval));
	const char **argv = emalloc(sizeof(char *) * argc);
	zend_string **strings = emalloc(sizeof(zend_string *) * argc);
	size_t i = 0;
	zval *val;

	ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(args_zval), val) {
		strings[i] = zval_get_string(val);
		argv[i] = ZSTR_VAL(strings[i]);
		i++;
	} ZEND_HASH_FOREACH_END();

	bool ok = wasi_config_set_argv(intern->config, argc, argv);

	for (size_t j = 0; j < i; j++) {
		zend_string_release(strings[j]);
	}
	efree(strings);
	efree(argv);

	if (!ok) {
		zend_throw_exception(wasm_ce_Exception,
			"Failed to set argv: arguments must be valid UTF-8", 0);
		RETURN_THROWS();
	}
}

PHP_METHOD(Wasm_WasiConfig, setEnv)
{
	zval *env_zval;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ARRAY(env_zval)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_wasi_config_t *intern = php_wasm_wasi_config_from_obj(Z_OBJ_P(ZEND_THIS));
	if (php_wasm_wasi_config_check_consumed(intern)) {
		RETURN_THROWS();
	}

	size_t count = zend_hash_num_elements(Z_ARRVAL_P(env_zval));
	const char **names = emalloc(sizeof(char *) * count);
	const char **values = emalloc(sizeof(char *) * count);
	zend_string **name_strings = emalloc(sizeof(zend_string *) * count);
	zend_string **value_strings = emalloc(sizeof(zend_string *) * count);
	size_t i = 0;
	zend_string *key;
	zval *val;

	ZEND_HASH_FOREACH_STR_KEY_VAL(Z_ARRVAL_P(env_zval), key, val) {
		if (!key) {
			for (size_t j = 0; j < i; j++) {
				zend_string_release(name_strings[j]);
				zend_string_release(value_strings[j]);
			}
			efree(names);
			efree(values);
			efree(name_strings);
			efree(value_strings);
			zend_throw_exception(wasm_ce_Exception,
				"Environment variables must have string keys", 0);
			RETURN_THROWS();
		}
		name_strings[i] = zend_string_copy(key);
		names[i] = ZSTR_VAL(name_strings[i]);
		value_strings[i] = zval_get_string(val);
		values[i] = ZSTR_VAL(value_strings[i]);
		i++;
	} ZEND_HASH_FOREACH_END();

	bool ok = wasi_config_set_env(intern->config, i, names, values);

	for (size_t j = 0; j < i; j++) {
		zend_string_release(name_strings[j]);
		zend_string_release(value_strings[j]);
	}
	efree(names);
	efree(values);
	efree(name_strings);
	efree(value_strings);

	if (!ok) {
		zend_throw_exception(wasm_ce_Exception,
			"Failed to set environment: names and values must be valid UTF-8", 0);
		RETURN_THROWS();
	}
}

PHP_METHOD(Wasm_WasiConfig, setStdinBytes)
{
	zend_string *data;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(data)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_wasi_config_t *intern = php_wasm_wasi_config_from_obj(Z_OBJ_P(ZEND_THIS));
	if (php_wasm_wasi_config_check_consumed(intern)) {
		RETURN_THROWS();
	}

	/* wasi_config_set_stdin_bytes takes ownership of the wasm_byte_vec_t */
	wasm_byte_vec_t binary;
	wasm_byte_vec_new(&binary, ZSTR_LEN(data), ZSTR_VAL(data));
	wasi_config_set_stdin_bytes(intern->config, &binary);
}

PHP_METHOD(Wasm_WasiConfig, inheritStdin)
{
	ZEND_PARSE_PARAMETERS_NONE();

	php_wasm_wasi_config_t *intern = php_wasm_wasi_config_from_obj(Z_OBJ_P(ZEND_THIS));
	if (php_wasm_wasi_config_check_consumed(intern)) {
		RETURN_THROWS();
	}

	wasi_config_inherit_stdin(intern->config);
}

PHP_METHOD(Wasm_WasiConfig, inheritStdout)
{
	ZEND_PARSE_PARAMETERS_NONE();

	php_wasm_wasi_config_t *intern = php_wasm_wasi_config_from_obj(Z_OBJ_P(ZEND_THIS));
	if (php_wasm_wasi_config_check_consumed(intern)) {
		RETURN_THROWS();
	}

	wasi_config_inherit_stdout(intern->config);
}

PHP_METHOD(Wasm_WasiConfig, inheritStderr)
{
	ZEND_PARSE_PARAMETERS_NONE();

	php_wasm_wasi_config_t *intern = php_wasm_wasi_config_from_obj(Z_OBJ_P(ZEND_THIS));
	if (php_wasm_wasi_config_check_consumed(intern)) {
		RETURN_THROWS();
	}

	wasi_config_inherit_stderr(intern->config);
}

PHP_METHOD(Wasm_WasiConfig, setStdoutFile)
{
	zend_string *path;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(path)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_wasi_config_t *intern = php_wasm_wasi_config_from_obj(Z_OBJ_P(ZEND_THIS));
	if (php_wasm_wasi_config_check_consumed(intern)) {
		RETURN_THROWS();
	}

	bool ok = wasi_config_set_stdout_file(intern->config, ZSTR_VAL(path));
	if (!ok) {
		zend_throw_exception(wasm_ce_Exception,
			"Failed to set stdout file", 0);
		RETURN_THROWS();
	}
}

PHP_METHOD(Wasm_WasiConfig, setStderrFile)
{
	zend_string *path;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(path)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_wasi_config_t *intern = php_wasm_wasi_config_from_obj(Z_OBJ_P(ZEND_THIS));
	if (php_wasm_wasi_config_check_consumed(intern)) {
		RETURN_THROWS();
	}

	bool ok = wasi_config_set_stderr_file(intern->config, ZSTR_VAL(path));
	if (!ok) {
		zend_throw_exception(wasm_ce_Exception,
			"Failed to set stderr file", 0);
		RETURN_THROWS();
	}
}

PHP_METHOD(Wasm_WasiConfig, preopenDir)
{
	zend_string *host_path;
	zend_string *guest_path;
	zval *dir_perms_zval = NULL;
	zval *file_perms_zval = NULL;

	ZEND_PARSE_PARAMETERS_START(2, 4)
		Z_PARAM_STR(host_path)
		Z_PARAM_STR(guest_path)
		Z_PARAM_OPTIONAL
		Z_PARAM_OBJECT_OF_CLASS(dir_perms_zval, wasm_ce_WasiDirPerms)
		Z_PARAM_OBJECT_OF_CLASS(file_perms_zval, wasm_ce_WasiFilePerms)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_wasi_config_t *intern = php_wasm_wasi_config_from_obj(Z_OBJ_P(ZEND_THIS));
	if (php_wasm_wasi_config_check_consumed(intern)) {
		RETURN_THROWS();
	}

	/* Default to Read for both perms */
	wasi_dir_perms dp = WASMTIME_WASI_DIR_PERMS_READ;
	wasi_file_perms fp = WASMTIME_WASI_FILE_PERMS_READ;

	if (dir_perms_zval) {
		zval *dp_val = zend_enum_fetch_case_value(Z_OBJ_P(dir_perms_zval));
		dp = (wasi_dir_perms)Z_LVAL_P(dp_val);
	}
	if (file_perms_zval) {
		zval *fp_val = zend_enum_fetch_case_value(Z_OBJ_P(file_perms_zval));
		fp = (wasi_file_perms)Z_LVAL_P(fp_val);
	}

	bool ok = wasi_config_preopen_dir(intern->config,
		ZSTR_VAL(host_path), ZSTR_VAL(guest_path), dp, fp);
	if (!ok) {
		zend_throw_exception(wasm_ce_Exception,
			"Failed to preopen directory", 0);
		RETURN_THROWS();
	}
}

/* ---- Arginfo ---- */

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Wasm_WasiConfig___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_WasiConfig_setArgv, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, args, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_WasiConfig_setEnv, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, env, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_WasiConfig_setStdinBytes, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, data, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_WasiConfig_inheritStdin, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_WasiConfig_inheritStdout, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_WasiConfig_inheritStderr, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_WasiConfig_setStdoutFile, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, path, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_WasiConfig_setStderrFile, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, path, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_WasiConfig_preopenDir, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, hostPath, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, guestPath, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO_WITH_DEFAULT_VALUE(0, dirPerms, Wasm\\WasiDirPerms, 0, "Wasm\\WasiDirPerms::Read")
	ZEND_ARG_OBJ_INFO_WITH_DEFAULT_VALUE(0, filePerms, Wasm\\WasiFilePerms, 0, "Wasm\\WasiFilePerms::Read")
ZEND_END_ARG_INFO()

static const zend_function_entry wasm_wasi_config_methods[] = {
	PHP_ME(Wasm_WasiConfig, __construct, arginfo_class_Wasm_WasiConfig___construct, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_WasiConfig, setArgv, arginfo_class_Wasm_WasiConfig_setArgv, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_WasiConfig, setEnv, arginfo_class_Wasm_WasiConfig_setEnv, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_WasiConfig, setStdinBytes, arginfo_class_Wasm_WasiConfig_setStdinBytes, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_WasiConfig, inheritStdin, arginfo_class_Wasm_WasiConfig_inheritStdin, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_WasiConfig, inheritStdout, arginfo_class_Wasm_WasiConfig_inheritStdout, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_WasiConfig, inheritStderr, arginfo_class_Wasm_WasiConfig_inheritStderr, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_WasiConfig, setStdoutFile, arginfo_class_Wasm_WasiConfig_setStdoutFile, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_WasiConfig, setStderrFile, arginfo_class_Wasm_WasiConfig_setStderrFile, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_WasiConfig, preopenDir, arginfo_class_Wasm_WasiConfig_preopenDir, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* ---- Registration ---- */

void php_wasm_register_wasi_config(void)
{
	zend_class_entry ce;

	INIT_NS_CLASS_ENTRY(ce, "Wasm", "WasiConfig", wasm_wasi_config_methods);
	wasm_ce_WasiConfig = zend_register_internal_class(&ce);
	wasm_ce_WasiConfig->ce_flags |= ZEND_ACC_FINAL | ZEND_ACC_NOT_SERIALIZABLE;
	wasm_ce_WasiConfig->create_object = php_wasm_wasi_config_create_object;
	wasm_ce_WasiConfig->default_object_handlers = &wasm_wasi_config_handlers;
	memcpy(&wasm_wasi_config_handlers, &std_object_handlers, sizeof(zend_object_handlers));
	wasm_wasi_config_handlers.offset = XtOffsetOf(php_wasm_wasi_config_t, std);
	wasm_wasi_config_handlers.free_obj = php_wasm_wasi_config_free_obj;
	wasm_wasi_config_handlers.clone_obj = NULL;
}
