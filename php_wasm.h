#ifndef PHP_WASM_H
#define PHP_WASM_H

#include "php.h"
#include <wasm.h>
#include <wasi.h>
#include <wasmtime/module.h>
#include <wasmtime/store.h>
#include <wasmtime/linker.h>
#include <stdbool.h>

#define PHP_WASM_EXTNAME "wasm"
#define PHP_WASM_VERSION "0.1.0"

extern zend_module_entry wasm_module_entry;
#define phpext_wasm_ptr &wasm_module_entry

#if defined(ZTS) && defined(COMPILE_DL_WASM)
ZEND_TSRMLS_CACHE_EXTERN()
#endif

PHP_MINIT_FUNCTION(wasm);
PHP_MINFO_FUNCTION(wasm);

/* Enum class entries (wasm_enums.c) */
extern zend_class_entry *wasm_ce_ValType;
extern zend_class_entry *wasm_ce_OptLevel;
extern zend_class_entry *wasm_ce_TrapCode;
extern zend_class_entry *wasm_ce_WasiDirPerms;
extern zend_class_entry *wasm_ce_WasiFilePerms;

void php_wasm_register_enums(void);

/* Exception class entries (wasm_exceptions.c) */
extern zend_class_entry *wasm_ce_Exception;
extern zend_class_entry *wasm_ce_CompileException;
extern zend_class_entry *wasm_ce_LinkException;
extern zend_class_entry *wasm_ce_TrapException;
extern zend_class_entry *wasm_ce_ResourceLimitException;

void php_wasm_register_exceptions(void);

/* Type class entries (wasm_types.c) */
extern zend_class_entry *wasm_ce_FuncType;
extern zend_class_entry *wasm_ce_GlobalType;
extern zend_class_entry *wasm_ce_FrameInfo;

/* FuncType internal struct */
typedef struct {
	wasm_functype_t *functype;
	zend_object std;
} php_wasm_functype_t;

#define Z_WASM_FUNCTYPE_P(zv) php_wasm_functype_from_obj(Z_OBJ_P(zv))

static inline php_wasm_functype_t *php_wasm_functype_from_obj(zend_object *obj)
{
	return (php_wasm_functype_t *)((char *)(obj) - XtOffsetOf(php_wasm_functype_t, std));
}

/* GlobalType internal struct */
typedef struct {
	wasm_globaltype_t *globaltype;
	bool owned;
	zend_object std;
} php_wasm_globaltype_t;

#define Z_WASM_GLOBALTYPE_P(zv) php_wasm_globaltype_from_obj(Z_OBJ_P(zv))

static inline php_wasm_globaltype_t *php_wasm_globaltype_from_obj(zend_object *obj)
{
	return (php_wasm_globaltype_t *)((char *)(obj) - XtOffsetOf(php_wasm_globaltype_t, std));
}

/* FrameInfo internal struct */
typedef struct {
	zend_string *module_name;
	zend_string *func_name;
	uint32_t func_index;
	size_t module_offset;
	zend_object std;
} php_wasm_frameinfo_t;

#define Z_WASM_FRAMEINFO_P(zv) php_wasm_frameinfo_from_obj(Z_OBJ_P(zv))

static inline php_wasm_frameinfo_t *php_wasm_frameinfo_from_obj(zend_object *obj)
{
	return (php_wasm_frameinfo_t *)((char *)(obj) - XtOffsetOf(php_wasm_frameinfo_t, std));
}

/* Shared helpers (wasm_types.c) */
wasm_valkind_t php_wasm_valtype_to_valkind(zend_long php_val);
bool php_wasm_valkind_to_valtype_zval(wasm_valkind_t kind, zval *result);

void php_wasm_register_types(void);

/* Config class entry (wasm_config.c) */
extern zend_class_entry *wasm_ce_Config;

typedef struct {
	wasm_config_t *config;
	bool consumed;
	zend_object std;
} php_wasm_config_t;

#define Z_WASM_CONFIG_P(zv) php_wasm_config_from_obj(Z_OBJ_P(zv))

static inline php_wasm_config_t *php_wasm_config_from_obj(zend_object *obj)
{
	return (php_wasm_config_t *)((char *)(obj) - XtOffsetOf(php_wasm_config_t, std));
}

void php_wasm_register_config(void);

/* WasiConfig class entry (wasm_wasi_config.c) */
extern zend_class_entry *wasm_ce_WasiConfig;

typedef struct {
	wasi_config_t *config;
	bool consumed;
	zend_object std;
} php_wasm_wasi_config_t;

#define Z_WASM_WASI_CONFIG_P(zv) php_wasm_wasi_config_from_obj(Z_OBJ_P(zv))

static inline php_wasm_wasi_config_t *php_wasm_wasi_config_from_obj(zend_object *obj)
{
	return (php_wasm_wasi_config_t *)((char *)(obj) - XtOffsetOf(php_wasm_wasi_config_t, std));
}

void php_wasm_register_wasi_config(void);

/* Engine class entry (wasm_engine.c) */
extern zend_class_entry *wasm_ce_Engine;

typedef struct {
	wasm_engine_t *engine;
	zend_object std;
} php_wasm_engine_t;

#define Z_WASM_ENGINE_P(zv) php_wasm_engine_from_obj(Z_OBJ_P(zv))

static inline php_wasm_engine_t *php_wasm_engine_from_obj(zend_object *obj)
{
	return (php_wasm_engine_t *)((char *)(obj) - XtOffsetOf(php_wasm_engine_t, std));
}

void php_wasm_register_engine(void);

/* Module class entry (wasm_module.c) */
extern zend_class_entry *wasm_ce_Module;

typedef struct {
	wasmtime_module_t *module;
	zval engine;
	zend_object std;
} php_wasm_module_t;

#define Z_WASM_MODULE_P(zv) php_wasm_module_from_obj(Z_OBJ_P(zv))

static inline php_wasm_module_t *php_wasm_module_from_obj(zend_object *obj)
{
	return (php_wasm_module_t *)((char *)(obj) - XtOffsetOf(php_wasm_module_t, std));
}

void php_wasm_register_module(void);

/* Store class entry (wasm_store.c) */
extern zend_class_entry *wasm_ce_Store;

typedef struct {
	wasmtime_store_t *store;
	zval engine;
	zend_object std;
} php_wasm_store_t;

#define Z_WASM_STORE_P(zv) php_wasm_store_from_obj(Z_OBJ_P(zv))

static inline php_wasm_store_t *php_wasm_store_from_obj(zend_object *obj)
{
	return (php_wasm_store_t *)((char *)(obj) - XtOffsetOf(php_wasm_store_t, std));
}

static inline wasmtime_context_t *php_wasm_store_context(php_wasm_store_t *intern)
{
	return wasmtime_store_context(intern->store);
}

void php_wasm_register_store(void);

/* Linker class entry (wasm_linker.c) */
extern zend_class_entry *wasm_ce_Linker;

/* Forward declaration */
typedef struct _php_wasm_linker_t php_wasm_linker_t;

/* Host function callback environment */
typedef struct php_wasm_host_func_env {
	zval closure;
	wasm_functype_t *functype;
	bool has_caller;
	php_wasm_linker_t *linker_intern;
	struct php_wasm_host_func_env *next;
} php_wasm_host_func_env_t;

struct _php_wasm_linker_t {
	wasmtime_linker_t *linker;
	zval engine;
	zval current_store;
	php_wasm_host_func_env_t *host_funcs;
	zend_object std;
};

#define Z_WASM_LINKER_P(zv) php_wasm_linker_from_obj(Z_OBJ_P(zv))

static inline php_wasm_linker_t *php_wasm_linker_from_obj(zend_object *obj)
{
	return (php_wasm_linker_t *)((char *)(obj) - XtOffsetOf(php_wasm_linker_t, std));
}

void php_wasm_register_linker(void);

/* Caller class entry (wasm_caller.c) */
extern zend_class_entry *wasm_ce_Caller;

typedef struct {
	wasmtime_caller_t *caller;
	bool valid;
	zval store;
	zend_object std;
} php_wasm_caller_t;

#define Z_WASM_CALLER_P(zv) php_wasm_caller_from_obj(Z_OBJ_P(zv))

static inline php_wasm_caller_t *php_wasm_caller_from_obj(zend_object *obj)
{
	return (php_wasm_caller_t *)((char *)(obj) - XtOffsetOf(php_wasm_caller_t, std));
}

void php_wasm_register_caller(void);

/* Instance class entry (wasm_instance.c) */
extern zend_class_entry *wasm_ce_Instance;

typedef struct {
	wasmtime_instance_t instance;
	zval store;
	zend_object std;
} php_wasm_instance_t;

#define Z_WASM_INSTANCE_P(zv) php_wasm_instance_from_obj(Z_OBJ_P(zv))

static inline php_wasm_instance_t *php_wasm_instance_from_obj(zend_object *obj)
{
	return (php_wasm_instance_t *)((char *)(obj) - XtOffsetOf(php_wasm_instance_t, std));
}

/* Func class entry (wasm_instance.c, methods added in wasm_func.c) */
extern zend_class_entry *wasm_ce_Func;

typedef struct {
	wasmtime_func_t func;
	wasm_functype_t *functype;
	zval store;
	zend_object std;
} php_wasm_func_t;

#define Z_WASM_FUNC_P(zv) php_wasm_func_from_obj(Z_OBJ_P(zv))

static inline php_wasm_func_t *php_wasm_func_from_obj(zend_object *obj)
{
	return (php_wasm_func_t *)((char *)(obj) - XtOffsetOf(php_wasm_func_t, std));
}

/* Memory class entry (wasm_instance.c, methods added in wasm_memory.c) */
extern zend_class_entry *wasm_ce_Memory;

typedef struct {
	wasmtime_memory_t memory;
	zval store;
	zend_object std;
} php_wasm_memory_t;

#define Z_WASM_MEMORY_P(zv) php_wasm_memory_from_obj(Z_OBJ_P(zv))

static inline php_wasm_memory_t *php_wasm_memory_from_obj(zend_object *obj)
{
	return (php_wasm_memory_t *)((char *)(obj) - XtOffsetOf(php_wasm_memory_t, std));
}

/* Table class entry (wasm_instance.c, methods added in wasm_table.c) */
extern zend_class_entry *wasm_ce_Table;

typedef struct {
	wasmtime_table_t table;
	zval store;
	zend_object std;
} php_wasm_table_t;

#define Z_WASM_TABLE_P(zv) php_wasm_table_from_obj(Z_OBJ_P(zv))

static inline php_wasm_table_t *php_wasm_table_from_obj(zend_object *obj)
{
	return (php_wasm_table_t *)((char *)(obj) - XtOffsetOf(php_wasm_table_t, std));
}

/* Global_ class entry (wasm_instance.c, methods added in wasm_global.c) */
extern zend_class_entry *wasm_ce_Global;

typedef struct {
	wasmtime_global_t global;
	zval store;
	zend_object std;
} php_wasm_global_t;

#define Z_WASM_GLOBAL_P(zv) php_wasm_global_from_obj(Z_OBJ_P(zv))

static inline php_wasm_global_t *php_wasm_global_from_obj(zend_object *obj)
{
	return (php_wasm_global_t *)((char *)(obj) - XtOffsetOf(php_wasm_global_t, std));
}

void php_wasm_register_instance(void);

/* Func methods (wasm_func.c) */
extern const zend_function_entry wasm_func_methods[];

/* Memory methods (wasm_memory.c) */
extern const zend_function_entry wasm_memory_methods[];

/* Global_ methods (wasm_global.c) */
extern const zend_function_entry wasm_global_methods[];

/* Table methods (wasm_table.c) */
extern const zend_function_entry wasm_table_methods[];

/* Trap helper (wasm_exceptions.c) */
void php_wasm_throw_trap(wasm_trap_t *trap);

/* Construction guard for classes that must not be user-constructed */
#define WASM_CHECK_INITIALIZED(intern, field, class_name) \
	if (UNEXPECTED(Z_TYPE((intern)->field) == IS_UNDEF)) { \
		zend_throw_exception(wasm_ce_Exception, \
			class_name " object is not properly initialized", 0); \
		RETURN_THROWS(); \
	}

/* Value conversion helpers (wasm_val_conv.c) */
bool php_wasm_val_to_zval(const wasmtime_val_t *val, zval *result, zval *store_zv);
bool php_wasm_zval_to_val(zval *zv, wasm_valkind_t expected, wasmtime_val_t *result);

#endif /* PHP_WASM_H */
