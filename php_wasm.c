#include "php_wasm.h"
#include <Zend/zend_enum.h>
#include <Zend/zend_exceptions.h>
#include "wasm_arginfo.h"
#include <ext/standard/info.h>
#include <wasmtime.h>

/* No module-level functions; define the empty table for zend_module_entry */
static const zend_function_entry ext_functions[] = {
	ZEND_FE_END
};

/* ---- Object handlers (defined per-class .c file, declared here) ---- */

extern zend_object *php_wasm_functype_create_object(zend_class_entry *ce);
extern void php_wasm_functype_free_obj(zend_object *object);
extern zend_object *php_wasm_globaltype_create_object(zend_class_entry *ce);
extern void php_wasm_globaltype_free_obj(zend_object *object);
extern zend_object *php_wasm_frameinfo_create_object(zend_class_entry *ce);
extern void php_wasm_frameinfo_free_obj(zend_object *object);
extern zend_object *php_wasm_config_create_object(zend_class_entry *ce);
extern void php_wasm_config_free_obj(zend_object *object);
extern zend_object *php_wasm_wasi_config_create_object(zend_class_entry *ce);
extern void php_wasm_wasi_config_free_obj(zend_object *object);
extern zend_object *php_wasm_engine_create_object(zend_class_entry *ce);
extern void php_wasm_engine_free_obj(zend_object *object);
extern zend_object *php_wasm_module_create_object(zend_class_entry *ce);
extern void php_wasm_module_free_obj(zend_object *object);
extern zend_object *php_wasm_store_create_object(zend_class_entry *ce);
extern void php_wasm_store_free_obj(zend_object *object);
extern zend_object *php_wasm_linker_create_object(zend_class_entry *ce);
extern void php_wasm_linker_free_obj(zend_object *object);
extern zend_object *php_wasm_caller_create_object(zend_class_entry *ce);
extern void php_wasm_caller_free_obj(zend_object *object);
extern zend_object *php_wasm_instance_create_object(zend_class_entry *ce);
extern void php_wasm_instance_free_obj(zend_object *object);
extern zend_object *php_wasm_func_create_object(zend_class_entry *ce);
extern void php_wasm_func_free_obj(zend_object *object);
extern zend_object *php_wasm_memory_create_object(zend_class_entry *ce);
extern void php_wasm_memory_free_obj(zend_object *object);
extern zend_object *php_wasm_table_create_object(zend_class_entry *ce);
extern void php_wasm_table_free_obj(zend_object *object);
extern zend_object *php_wasm_global_create_object(zend_class_entry *ce);
extern void php_wasm_global_free_obj(zend_object *object);

/* ---- Per-class object handler storage ---- */

static zend_object_handlers wasm_functype_handlers;
static zend_object_handlers wasm_globaltype_handlers;
static zend_object_handlers wasm_frameinfo_handlers;
static zend_object_handlers wasm_config_handlers;
static zend_object_handlers wasm_wasi_config_handlers;
static zend_object_handlers wasm_engine_handlers;
static zend_object_handlers wasm_module_handlers;
static zend_object_handlers wasm_store_handlers;
static zend_object_handlers wasm_linker_handlers;
static zend_object_handlers wasm_caller_handlers;
static zend_object_handlers wasm_instance_handlers;
static zend_object_handlers wasm_func_handlers;
static zend_object_handlers wasm_memory_handlers;
static zend_object_handlers wasm_table_handlers;
static zend_object_handlers wasm_global_handlers;

/* Helper to set up custom object handlers on a class entry */
#define SETUP_HANDLERS(ce, handlers, struct_type, create_fn, free_fn) \
	do { \
		(ce)->create_object = (create_fn); \
		(ce)->default_object_handlers = &(handlers); \
		memcpy(&(handlers), &std_object_handlers, sizeof(zend_object_handlers)); \
		(handlers).offset = XtOffsetOf(struct_type, std); \
		(handlers).free_obj = (free_fn); \
		(handlers).clone_obj = NULL; \
	} while (0)

PHP_MINIT_FUNCTION(wasm)
{
	/* Enums */
	wasm_ce_ValType = register_class_Wasm_ValType();
	wasm_ce_OptLevel = register_class_Wasm_OptLevel();
	wasm_ce_TrapCode = register_class_Wasm_TrapCode();
	wasm_ce_WasiDirPerms = register_class_Wasm_WasiDirPerms();
	wasm_ce_WasiFilePerms = register_class_Wasm_WasiFilePerms();

	/* Exceptions */
	wasm_ce_Exception = register_class_Wasm_Exception(zend_ce_exception);
	wasm_ce_CompileException = register_class_Wasm_CompileException(wasm_ce_Exception);
	wasm_ce_LinkException = register_class_Wasm_LinkException(wasm_ce_Exception);
	wasm_ce_TrapException = register_class_Wasm_TrapException(wasm_ce_Exception);

	/* TrapException properties - must be declared before child classes are registered */
	zval default_val;

	zend_string *prop_trap_code = zend_string_init_interned("trapCode", sizeof("trapCode") - 1, 1);
	ZVAL_NULL(&default_val);
	zend_declare_property_ex(wasm_ce_TrapException, prop_trap_code, &default_val, ZEND_ACC_PROTECTED, NULL);
	zend_string_release(prop_trap_code);

	zend_string *prop_wasm_trace = zend_string_init_interned("wasmTrace", sizeof("wasmTrace") - 1, 1);
	ZVAL_NULL(&default_val);
	zend_declare_property_ex(wasm_ce_TrapException, prop_wasm_trace, &default_val, ZEND_ACC_PROTECTED, NULL);
	zend_string_release(prop_wasm_trace);

	wasm_ce_ResourceLimitException = register_class_Wasm_ResourceLimitException(wasm_ce_TrapException);

	/* Type classes */
	wasm_ce_FuncType = register_class_Wasm_FuncType();
	SETUP_HANDLERS(wasm_ce_FuncType, wasm_functype_handlers,
		php_wasm_functype_t, php_wasm_functype_create_object, php_wasm_functype_free_obj);

	wasm_ce_GlobalType = register_class_Wasm_GlobalType();
	SETUP_HANDLERS(wasm_ce_GlobalType, wasm_globaltype_handlers,
		php_wasm_globaltype_t, php_wasm_globaltype_create_object, php_wasm_globaltype_free_obj);

	wasm_ce_FrameInfo = register_class_Wasm_FrameInfo();
	SETUP_HANDLERS(wasm_ce_FrameInfo, wasm_frameinfo_handlers,
		php_wasm_frameinfo_t, php_wasm_frameinfo_create_object, php_wasm_frameinfo_free_obj);

	/* Config */
	wasm_ce_Config = register_class_Wasm_Config();
	SETUP_HANDLERS(wasm_ce_Config, wasm_config_handlers,
		php_wasm_config_t, php_wasm_config_create_object, php_wasm_config_free_obj);

	/* WasiConfig */
	wasm_ce_WasiConfig = register_class_Wasm_WasiConfig();
	SETUP_HANDLERS(wasm_ce_WasiConfig, wasm_wasi_config_handlers,
		php_wasm_wasi_config_t, php_wasm_wasi_config_create_object, php_wasm_wasi_config_free_obj);

	/* Engine */
	wasm_ce_Engine = register_class_Wasm_Engine();
	SETUP_HANDLERS(wasm_ce_Engine, wasm_engine_handlers,
		php_wasm_engine_t, php_wasm_engine_create_object, php_wasm_engine_free_obj);

	/* Module */
	wasm_ce_Module = register_class_Wasm_Module();
	SETUP_HANDLERS(wasm_ce_Module, wasm_module_handlers,
		php_wasm_module_t, php_wasm_module_create_object, php_wasm_module_free_obj);

	/* Store */
	wasm_ce_Store = register_class_Wasm_Store();
	SETUP_HANDLERS(wasm_ce_Store, wasm_store_handlers,
		php_wasm_store_t, php_wasm_store_create_object, php_wasm_store_free_obj);

	/* Linker */
	wasm_ce_Linker = register_class_Wasm_Linker();
	SETUP_HANDLERS(wasm_ce_Linker, wasm_linker_handlers,
		php_wasm_linker_t, php_wasm_linker_create_object, php_wasm_linker_free_obj);

	/* Caller */
	wasm_ce_Caller = register_class_Wasm_Caller();
	SETUP_HANDLERS(wasm_ce_Caller, wasm_caller_handlers,
		php_wasm_caller_t, php_wasm_caller_create_object, php_wasm_caller_free_obj);

	/* Instance and export classes */
	wasm_ce_Func = register_class_Wasm_Func();
	SETUP_HANDLERS(wasm_ce_Func, wasm_func_handlers,
		php_wasm_func_t, php_wasm_func_create_object, php_wasm_func_free_obj);

	wasm_ce_Memory = register_class_Wasm_Memory();
	SETUP_HANDLERS(wasm_ce_Memory, wasm_memory_handlers,
		php_wasm_memory_t, php_wasm_memory_create_object, php_wasm_memory_free_obj);

	wasm_ce_Table = register_class_Wasm_Table();
	SETUP_HANDLERS(wasm_ce_Table, wasm_table_handlers,
		php_wasm_table_t, php_wasm_table_create_object, php_wasm_table_free_obj);

	wasm_ce_Global = register_class_Wasm_Global_();
	SETUP_HANDLERS(wasm_ce_Global, wasm_global_handlers,
		php_wasm_global_t, php_wasm_global_create_object, php_wasm_global_free_obj);

	wasm_ce_Instance = register_class_Wasm_Instance();
	SETUP_HANDLERS(wasm_ce_Instance, wasm_instance_handlers,
		php_wasm_instance_t, php_wasm_instance_create_object, php_wasm_instance_free_obj);

	return SUCCESS;
}

PHP_MINFO_FUNCTION(wasm)
{
	php_info_print_table_start();
	php_info_print_table_header(2, "wasm support", "enabled");
	php_info_print_table_row(2, "Extension version", PHP_WASM_VERSION);
	php_info_print_table_row(2, "Wasmtime version", WASMTIME_VERSION);
	php_info_print_table_end();
}

zend_module_entry wasm_module_entry = {
	STANDARD_MODULE_HEADER,
	PHP_WASM_EXTNAME,
	ext_functions,
	PHP_MINIT(wasm),
	NULL, /* MSHUTDOWN */
	NULL, /* RINIT */
	NULL, /* RSHUTDOWN */
	PHP_MINFO(wasm),
	PHP_WASM_VERSION,
	STANDARD_MODULE_PROPERTIES
};

#ifdef COMPILE_DL_WASM
# ifdef ZTS
ZEND_TSRMLS_CACHE_DEFINE()
# endif
ZEND_GET_MODULE(wasm)
#endif
