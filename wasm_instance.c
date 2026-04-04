#include "php_wasm.h"
#include <Zend/zend_exceptions.h>
#include <wasmtime.h>

/* ======================================================================
 * Export classes: Func, Memory, Table, Global_
 *
 * These are registered with struct + lifecycle only (no methods).
 * Methods will be added in Tasks 11-14.
 * ====================================================================== */

/* ---- Func ---- */

zend_class_entry *wasm_ce_Func;
static zend_object_handlers wasm_func_handlers;

static zend_object *php_wasm_func_create_object(zend_class_entry *ce)
{
	php_wasm_func_t *intern = zend_object_alloc(sizeof(php_wasm_func_t), ce);
	memset(&intern->func, 0, sizeof(wasmtime_func_t));
	intern->functype = NULL;
	ZVAL_UNDEF(&intern->store);
	zend_object_std_init(&intern->std, ce);
	object_properties_init(&intern->std, ce);
	return &intern->std;
}

static void php_wasm_func_free_obj(zend_object *object)
{
	php_wasm_func_t *intern = php_wasm_func_from_obj(object);
	if (intern->functype) {
		wasm_functype_delete(intern->functype);
		intern->functype = NULL;
	}
	zval_ptr_dtor(&intern->store);
	zend_object_std_dtor(&intern->std);
}

/* ---- Memory ---- */

zend_class_entry *wasm_ce_Memory;
static zend_object_handlers wasm_memory_handlers;

static zend_object *php_wasm_memory_create_object(zend_class_entry *ce)
{
	php_wasm_memory_t *intern = zend_object_alloc(sizeof(php_wasm_memory_t), ce);
	memset(&intern->memory, 0, sizeof(wasmtime_memory_t));
	ZVAL_UNDEF(&intern->store);
	zend_object_std_init(&intern->std, ce);
	object_properties_init(&intern->std, ce);
	return &intern->std;
}

static void php_wasm_memory_free_obj(zend_object *object)
{
	php_wasm_memory_t *intern = php_wasm_memory_from_obj(object);
	zval_ptr_dtor(&intern->store);
	zend_object_std_dtor(&intern->std);
}

/* ---- Table ---- */

zend_class_entry *wasm_ce_Table;
static zend_object_handlers wasm_table_handlers;

static zend_object *php_wasm_table_create_object(zend_class_entry *ce)
{
	php_wasm_table_t *intern = zend_object_alloc(sizeof(php_wasm_table_t), ce);
	memset(&intern->table, 0, sizeof(wasmtime_table_t));
	ZVAL_UNDEF(&intern->store);
	zend_object_std_init(&intern->std, ce);
	object_properties_init(&intern->std, ce);
	return &intern->std;
}

static void php_wasm_table_free_obj(zend_object *object)
{
	php_wasm_table_t *intern = php_wasm_table_from_obj(object);
	zval_ptr_dtor(&intern->store);
	zend_object_std_dtor(&intern->std);
}

/* ---- Global_ ---- */

zend_class_entry *wasm_ce_Global;
static zend_object_handlers wasm_global_handlers;

static zend_object *php_wasm_global_create_object(zend_class_entry *ce)
{
	php_wasm_global_t *intern = zend_object_alloc(sizeof(php_wasm_global_t), ce);
	memset(&intern->global, 0, sizeof(wasmtime_global_t));
	ZVAL_UNDEF(&intern->store);
	zend_object_std_init(&intern->std, ce);
	object_properties_init(&intern->std, ce);
	return &intern->std;
}

static void php_wasm_global_free_obj(zend_object *object)
{
	php_wasm_global_t *intern = php_wasm_global_from_obj(object);
	zval_ptr_dtor(&intern->store);
	zend_object_std_dtor(&intern->std);
}

/* ======================================================================
 * Instance class
 * ====================================================================== */

zend_class_entry *wasm_ce_Instance;
static zend_object_handlers wasm_instance_handlers;

/* ---- Object lifecycle ---- */

static zend_object *php_wasm_instance_create_object(zend_class_entry *ce)
{
	php_wasm_instance_t *intern = zend_object_alloc(sizeof(php_wasm_instance_t), ce);
	memset(&intern->instance, 0, sizeof(wasmtime_instance_t));
	ZVAL_UNDEF(&intern->store);
	zend_object_std_init(&intern->std, ce);
	object_properties_init(&intern->std, ce);
	return &intern->std;
}

static void php_wasm_instance_free_obj(zend_object *object)
{
	php_wasm_instance_t *intern = php_wasm_instance_from_obj(object);
	zval_ptr_dtor(&intern->store);
	zend_object_std_dtor(&intern->std);
}

/* ---- Methods ---- */

PHP_METHOD(Wasm_Instance, getFunc)
{
	zend_string *name;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_instance_t *intern = php_wasm_instance_from_obj(Z_OBJ_P(ZEND_THIS));
	WASM_CHECK_INITIALIZED(intern, store, "Wasm\\Instance");
	wasmtime_context_t *ctx = php_wasm_store_context(Z_WASM_STORE_P(&intern->store));

	wasmtime_extern_t item;
	bool found = wasmtime_instance_export_get(
		ctx, &intern->instance, ZSTR_VAL(name), ZSTR_LEN(name), &item);

	if (!found || item.kind != WASMTIME_EXTERN_FUNC) {
		RETURN_NULL();
	}

	object_init_ex(return_value, wasm_ce_Func);
	php_wasm_func_t *func_intern = Z_WASM_FUNC_P(return_value);
	func_intern->func = item.of.func;
	ZVAL_COPY(&func_intern->store, &intern->store);
	func_intern->functype = wasmtime_func_type(ctx, &func_intern->func);
}

PHP_METHOD(Wasm_Instance, getMemory)
{
	zend_string *name;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_instance_t *intern = php_wasm_instance_from_obj(Z_OBJ_P(ZEND_THIS));
	WASM_CHECK_INITIALIZED(intern, store, "Wasm\\Instance");
	wasmtime_context_t *ctx = php_wasm_store_context(Z_WASM_STORE_P(&intern->store));

	wasmtime_extern_t item;
	bool found = wasmtime_instance_export_get(
		ctx, &intern->instance, ZSTR_VAL(name), ZSTR_LEN(name), &item);

	if (!found || item.kind != WASMTIME_EXTERN_MEMORY) {
		RETURN_NULL();
	}

	object_init_ex(return_value, wasm_ce_Memory);
	php_wasm_memory_t *mem_intern = Z_WASM_MEMORY_P(return_value);
	mem_intern->memory = item.of.memory;
	ZVAL_COPY(&mem_intern->store, &intern->store);
}

PHP_METHOD(Wasm_Instance, getTable)
{
	zend_string *name;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_instance_t *intern = php_wasm_instance_from_obj(Z_OBJ_P(ZEND_THIS));
	WASM_CHECK_INITIALIZED(intern, store, "Wasm\\Instance");
	wasmtime_context_t *ctx = php_wasm_store_context(Z_WASM_STORE_P(&intern->store));

	wasmtime_extern_t item;
	bool found = wasmtime_instance_export_get(
		ctx, &intern->instance, ZSTR_VAL(name), ZSTR_LEN(name), &item);

	if (!found || item.kind != WASMTIME_EXTERN_TABLE) {
		RETURN_NULL();
	}

	object_init_ex(return_value, wasm_ce_Table);
	php_wasm_table_t *table_intern = Z_WASM_TABLE_P(return_value);
	table_intern->table = item.of.table;
	ZVAL_COPY(&table_intern->store, &intern->store);
}

PHP_METHOD(Wasm_Instance, getGlobal)
{
	zend_string *name;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_instance_t *intern = php_wasm_instance_from_obj(Z_OBJ_P(ZEND_THIS));
	WASM_CHECK_INITIALIZED(intern, store, "Wasm\\Instance");
	wasmtime_context_t *ctx = php_wasm_store_context(Z_WASM_STORE_P(&intern->store));

	wasmtime_extern_t item;
	bool found = wasmtime_instance_export_get(
		ctx, &intern->instance, ZSTR_VAL(name), ZSTR_LEN(name), &item);

	if (!found || item.kind != WASMTIME_EXTERN_GLOBAL) {
		RETURN_NULL();
	}

	object_init_ex(return_value, wasm_ce_Global);
	php_wasm_global_t *global_intern = Z_WASM_GLOBAL_P(return_value);
	global_intern->global = item.of.global;
	ZVAL_COPY(&global_intern->store, &intern->store);
}

/* ---- Arginfo ---- */

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_Wasm_Instance_getFunc, 0, 1, Wasm\\Func, 1)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_Wasm_Instance_getMemory, 0, 1, Wasm\\Memory, 1)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_Wasm_Instance_getTable, 0, 1, Wasm\\Table, 1)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_Wasm_Instance_getGlobal, 0, 1, Wasm\\Global_, 1)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
ZEND_END_ARG_INFO()

static const zend_function_entry wasm_instance_methods[] = {
	PHP_ME(Wasm_Instance, getFunc, arginfo_class_Wasm_Instance_getFunc, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_Instance, getMemory, arginfo_class_Wasm_Instance_getMemory, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_Instance, getTable, arginfo_class_Wasm_Instance_getTable, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_Instance, getGlobal, arginfo_class_Wasm_Instance_getGlobal, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* ---- Registration ---- */

#define REGISTER_EXPORT_CLASS(ce_ptr, handlers, name, create_fn, free_fn, struct_type) \
	do { \
		zend_class_entry _ce; \
		INIT_NS_CLASS_ENTRY(_ce, "Wasm", name, NULL); \
		ce_ptr = zend_register_internal_class(&_ce); \
		ce_ptr->ce_flags |= ZEND_ACC_FINAL | ZEND_ACC_NOT_SERIALIZABLE; \
		ce_ptr->create_object = create_fn; \
		ce_ptr->default_object_handlers = &handlers; \
		memcpy(&handlers, &std_object_handlers, sizeof(zend_object_handlers)); \
		handlers.offset = XtOffsetOf(struct_type, std); \
		handlers.free_obj = free_fn; \
		handlers.clone_obj = NULL; \
	} while (0)

void php_wasm_register_instance(void)
{
	/* Register Func class with methods from wasm_func.c */
	{
		zend_class_entry _ce;
		INIT_NS_CLASS_ENTRY(_ce, "Wasm", "Func", wasm_func_methods);
		wasm_ce_Func = zend_register_internal_class(&_ce);
		wasm_ce_Func->ce_flags |= ZEND_ACC_FINAL | ZEND_ACC_NOT_SERIALIZABLE;
		wasm_ce_Func->create_object = php_wasm_func_create_object;
		wasm_ce_Func->default_object_handlers = &wasm_func_handlers;
		memcpy(&wasm_func_handlers, &std_object_handlers, sizeof(zend_object_handlers));
		wasm_func_handlers.offset = XtOffsetOf(php_wasm_func_t, std);
		wasm_func_handlers.free_obj = php_wasm_func_free_obj;
		wasm_func_handlers.clone_obj = NULL;
	}

	/* Register Memory class with methods from wasm_memory.c */
	{
		zend_class_entry _ce;
		INIT_NS_CLASS_ENTRY(_ce, "Wasm", "Memory", wasm_memory_methods);
		wasm_ce_Memory = zend_register_internal_class(&_ce);
		wasm_ce_Memory->ce_flags |= ZEND_ACC_FINAL | ZEND_ACC_NOT_SERIALIZABLE;
		wasm_ce_Memory->create_object = php_wasm_memory_create_object;
		wasm_ce_Memory->default_object_handlers = &wasm_memory_handlers;
		memcpy(&wasm_memory_handlers, &std_object_handlers, sizeof(zend_object_handlers));
		wasm_memory_handlers.offset = XtOffsetOf(php_wasm_memory_t, std);
		wasm_memory_handlers.free_obj = php_wasm_memory_free_obj;
		wasm_memory_handlers.clone_obj = NULL;
	}

	/* Register Table class with methods from wasm_table.c */
	{
		zend_class_entry _ce;
		INIT_NS_CLASS_ENTRY(_ce, "Wasm", "Table", wasm_table_methods);
		wasm_ce_Table = zend_register_internal_class(&_ce);
		wasm_ce_Table->ce_flags |= ZEND_ACC_FINAL | ZEND_ACC_NOT_SERIALIZABLE;
		wasm_ce_Table->create_object = php_wasm_table_create_object;
		wasm_ce_Table->default_object_handlers = &wasm_table_handlers;
		memcpy(&wasm_table_handlers, &std_object_handlers, sizeof(zend_object_handlers));
		wasm_table_handlers.offset = XtOffsetOf(php_wasm_table_t, std);
		wasm_table_handlers.free_obj = php_wasm_table_free_obj;
		wasm_table_handlers.clone_obj = NULL;
	}

	/* Register Global_ class with methods from wasm_global.c */
	{
		zend_class_entry _ce;
		INIT_NS_CLASS_ENTRY(_ce, "Wasm", "Global_", wasm_global_methods);
		wasm_ce_Global = zend_register_internal_class(&_ce);
		wasm_ce_Global->ce_flags |= ZEND_ACC_FINAL | ZEND_ACC_NOT_SERIALIZABLE;
		wasm_ce_Global->create_object = php_wasm_global_create_object;
		wasm_ce_Global->default_object_handlers = &wasm_global_handlers;
		memcpy(&wasm_global_handlers, &std_object_handlers, sizeof(zend_object_handlers));
		wasm_global_handlers.offset = XtOffsetOf(php_wasm_global_t, std);
		wasm_global_handlers.free_obj = php_wasm_global_free_obj;
		wasm_global_handlers.clone_obj = NULL;
	}

	/* Register Instance class */
	zend_class_entry ce;

	INIT_NS_CLASS_ENTRY(ce, "Wasm", "Instance", wasm_instance_methods);
	wasm_ce_Instance = zend_register_internal_class(&ce);
	wasm_ce_Instance->ce_flags |= ZEND_ACC_FINAL | ZEND_ACC_NOT_SERIALIZABLE;
	wasm_ce_Instance->create_object = php_wasm_instance_create_object;
	wasm_ce_Instance->default_object_handlers = &wasm_instance_handlers;
	memcpy(&wasm_instance_handlers, &std_object_handlers, sizeof(zend_object_handlers));
	wasm_instance_handlers.offset = XtOffsetOf(php_wasm_instance_t, std);
	wasm_instance_handlers.free_obj = php_wasm_instance_free_obj;
	wasm_instance_handlers.clone_obj = NULL;
}
