#include "php_wasm.h"
#include <wasm.h>
#include <Zend/zend_enum.h>
#include <Zend/zend_exceptions.h>

/* ---- Class entries ---- */

zend_class_entry *wasm_ce_FuncType;
zend_class_entry *wasm_ce_GlobalType;
zend_class_entry *wasm_ce_FrameInfo;

/* ---- Object handlers ---- */

static zend_object_handlers wasm_functype_handlers;
static zend_object_handlers wasm_globaltype_handlers;
static zend_object_handlers wasm_frameinfo_handlers;

/* ---- ValType <-> wasm_valkind_t conversion ---- */

/*
 * PHP ValType enum values: I32=0, I64=1, F32=2, F64=3, FuncRef=4, ExternRef=5
 * wasm_valkind_t values:   WASM_I32=0, WASM_I64=1, WASM_F32=2, WASM_F64=3,
 *                          WASM_EXTERNREF=128, WASM_FUNCREF=129
 */

wasm_valkind_t php_wasm_valtype_to_valkind(zend_long php_val)
{
	switch (php_val) {
		case 0: return WASM_I32;
		case 1: return WASM_I64;
		case 2: return WASM_F32;
		case 3: return WASM_F64;
		case 4: return WASM_FUNCREF;
		case 5: return WASM_EXTERNREF;
		default: return (wasm_valkind_t)-1;
	}
}

bool php_wasm_valkind_to_valtype_zval(wasm_valkind_t kind, zval *result)
{
	const char *name;

	switch (kind) {
		case WASM_I32:      name = "I32"; break;
		case WASM_I64:      name = "I64"; break;
		case WASM_F32:      name = "F32"; break;
		case WASM_F64:      name = "F64"; break;
		case WASM_FUNCREF:  name = "FuncRef"; break;
		case WASM_EXTERNREF: name = "ExternRef"; break;
		default: return false;
	}

	zend_object *case_obj = zend_enum_get_case_cstr(wasm_ce_ValType, name);
	if (!case_obj) {
		return false;
	}

	ZVAL_OBJ_COPY(result, case_obj);
	return true;
}

/* ========================================================================== */
/* FuncType                                                                   */
/* ========================================================================== */

static zend_object *php_wasm_functype_create_object(zend_class_entry *ce)
{
	php_wasm_functype_t *intern = zend_object_alloc(sizeof(php_wasm_functype_t), ce);
	intern->functype = NULL;
	zend_object_std_init(&intern->std, ce);
	object_properties_init(&intern->std, ce);
	return &intern->std;
}

static void php_wasm_functype_free_obj(zend_object *object)
{
	php_wasm_functype_t *intern = php_wasm_functype_from_obj(object);
	if (intern->functype) {
		wasm_functype_delete(intern->functype);
		intern->functype = NULL;
	}
	zend_object_std_dtor(&intern->std);
}

/* Build a PHP array of ValType enum cases from a wasm_valtype_vec_t */
static void php_wasm_valtype_vec_to_array(const wasm_valtype_vec_t *vec, zval *result)
{
	array_init_size(result, vec->size);

	for (size_t i = 0; i < vec->size; i++) {
		wasm_valkind_t kind = wasm_valtype_kind(vec->data[i]);
		zval enum_case;
		php_wasm_valkind_to_valtype_zval(kind, &enum_case);
		zend_hash_next_index_insert_new(Z_ARRVAL_P(result), &enum_case);
	}
}

/*
 * Validate that a PHP array contains only ValType enum cases. On success,
 * populates the pre-allocated valtypes array and returns true.
 */
static bool php_wasm_validate_valtype_array(
	zval *arr, uint32_t arg_num, wasm_valtype_t **valtypes, size_t *count)
{
	HashTable *ht = Z_ARRVAL_P(arr);
	*count = zend_hash_num_elements(ht);

	if (*count == 0) {
		return true;
	}

	zval *elem;
	size_t i = 0;
	ZEND_HASH_FOREACH_VAL(ht, elem) {
		if (Z_TYPE_P(elem) != IS_OBJECT ||
			!instanceof_function(Z_OBJCE_P(elem), wasm_ce_ValType)) {
			zend_argument_type_error(arg_num,
				"must contain only Wasm\\ValType cases");
			/* Clean up already-allocated valtypes */
			for (size_t j = 0; j < i; j++) {
				wasm_valtype_delete(valtypes[j]);
			}
			return false;
		}

		zval *value_zval = zend_enum_fetch_case_value(Z_OBJ_P(elem));
		wasm_valkind_t kind = php_wasm_valtype_to_valkind(Z_LVAL_P(value_zval));
		valtypes[i] = wasm_valtype_new(kind);
		i++;
	} ZEND_HASH_FOREACH_END();

	return true;
}

PHP_METHOD(Wasm_FuncType, __construct)
{
	zval *params_arr, *results_arr;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ARRAY(params_arr)
		Z_PARAM_ARRAY(results_arr)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_functype_t *intern = php_wasm_functype_from_obj(Z_OBJ_P(ZEND_THIS));

	size_t params_count = zend_hash_num_elements(Z_ARRVAL_P(params_arr));
	size_t results_count = zend_hash_num_elements(Z_ARRVAL_P(results_arr));

	wasm_valtype_t **params_vt = NULL;
	wasm_valtype_t **results_vt = NULL;

	if (params_count > 0) {
		params_vt = safe_emalloc(params_count, sizeof(wasm_valtype_t *), 0);
	}
	if (results_count > 0) {
		results_vt = safe_emalloc(results_count, sizeof(wasm_valtype_t *), 0);
	}

	if (!php_wasm_validate_valtype_array(params_arr, 1, params_vt, &params_count)) {
		if (params_vt) {
			efree(params_vt);
		}
		if (results_vt) {
			efree(results_vt);
		}
		RETURN_THROWS();
	}

	if (!php_wasm_validate_valtype_array(results_arr, 2, results_vt, &results_count)) {
		for (size_t i = 0; i < params_count; i++) {
			wasm_valtype_delete(params_vt[i]);
		}
		if (params_vt) {
			efree(params_vt);
		}
		if (results_vt) {
			efree(results_vt);
		}
		RETURN_THROWS();
	}

	wasm_valtype_vec_t params_vec, results_vec;
	wasm_valtype_vec_new(&params_vec, params_count, params_vt);
	wasm_valtype_vec_new(&results_vec, results_count, results_vt);

	if (params_vt) {
		efree(params_vt);
	}
	if (results_vt) {
		efree(results_vt);
	}

	/* wasm_functype_new takes ownership of both vectors */
	intern->functype = wasm_functype_new(&params_vec, &results_vec);
	if (!intern->functype) {
		zend_throw_exception(zend_ce_exception,
			"Failed to create FuncType", 0);
		RETURN_THROWS();
	}
}

PHP_METHOD(Wasm_FuncType, getParams)
{
	ZEND_PARSE_PARAMETERS_NONE();

	php_wasm_functype_t *intern = php_wasm_functype_from_obj(Z_OBJ_P(ZEND_THIS));

	if (!intern->functype) {
		zend_throw_exception(zend_ce_exception,
			"FuncType is not initialized", 0);
		RETURN_THROWS();
	}

	const wasm_valtype_vec_t *params = wasm_functype_params(intern->functype);
	php_wasm_valtype_vec_to_array(params, return_value);
}

PHP_METHOD(Wasm_FuncType, getResults)
{
	ZEND_PARSE_PARAMETERS_NONE();

	php_wasm_functype_t *intern = php_wasm_functype_from_obj(Z_OBJ_P(ZEND_THIS));

	if (!intern->functype) {
		zend_throw_exception(zend_ce_exception,
			"FuncType is not initialized", 0);
		RETURN_THROWS();
	}

	const wasm_valtype_vec_t *results = wasm_functype_results(intern->functype);
	php_wasm_valtype_vec_to_array(results, return_value);
}

/* ---- FuncType arginfo ---- */

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Wasm_FuncType___construct, 0, 0, 2)
	ZEND_ARG_TYPE_INFO(0, params, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, results, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_FuncType_getParams, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_FuncType_getResults, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

static const zend_function_entry wasm_functype_methods[] = {
	PHP_ME(Wasm_FuncType, __construct, arginfo_class_Wasm_FuncType___construct, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_FuncType, getParams, arginfo_class_Wasm_FuncType_getParams, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_FuncType, getResults, arginfo_class_Wasm_FuncType_getResults, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* ========================================================================== */
/* GlobalType                                                                 */
/* ========================================================================== */

static zend_object *php_wasm_globaltype_create_object(zend_class_entry *ce)
{
	php_wasm_globaltype_t *intern = zend_object_alloc(sizeof(php_wasm_globaltype_t), ce);
	intern->globaltype = NULL;
	intern->owned = false;
	zend_object_std_init(&intern->std, ce);
	object_properties_init(&intern->std, ce);
	return &intern->std;
}

static void php_wasm_globaltype_free_obj(zend_object *object)
{
	php_wasm_globaltype_t *intern = php_wasm_globaltype_from_obj(object);
	if (intern->globaltype && intern->owned) {
		wasm_globaltype_delete(intern->globaltype);
		intern->globaltype = NULL;
	}
	zend_object_std_dtor(&intern->std);
}

PHP_METHOD(Wasm_GlobalType, getValType)
{
	ZEND_PARSE_PARAMETERS_NONE();

	php_wasm_globaltype_t *intern = php_wasm_globaltype_from_obj(Z_OBJ_P(ZEND_THIS));

	if (UNEXPECTED(!intern->globaltype)) {
		zend_throw_exception(wasm_ce_Exception,
			"Wasm\\GlobalType object is not properly initialized", 0);
		RETURN_THROWS();
	}

	const wasm_valtype_t *vt = wasm_globaltype_content(intern->globaltype);
	wasm_valkind_t kind = wasm_valtype_kind(vt);

	if (!php_wasm_valkind_to_valtype_zval(kind, return_value)) {
		zend_throw_exception(zend_ce_exception,
			"Unknown value type", 0);
		RETURN_THROWS();
	}
}

PHP_METHOD(Wasm_GlobalType, isMutable)
{
	ZEND_PARSE_PARAMETERS_NONE();

	php_wasm_globaltype_t *intern = php_wasm_globaltype_from_obj(Z_OBJ_P(ZEND_THIS));

	if (UNEXPECTED(!intern->globaltype)) {
		zend_throw_exception(wasm_ce_Exception,
			"Wasm\\GlobalType object is not properly initialized", 0);
		RETURN_THROWS();
	}

	wasm_mutability_t mut = wasm_globaltype_mutability(intern->globaltype);
	RETURN_BOOL(mut == WASM_VAR);
}

/* ---- GlobalType arginfo ---- */

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_Wasm_GlobalType_getValType, 0, 0, Wasm\\ValType, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_GlobalType_isMutable, 0, 0, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

static const zend_function_entry wasm_globaltype_methods[] = {
	PHP_ME(Wasm_GlobalType, getValType, arginfo_class_Wasm_GlobalType_getValType, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_GlobalType, isMutable, arginfo_class_Wasm_GlobalType_isMutable, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* ========================================================================== */
/* FrameInfo                                                                  */
/* ========================================================================== */

static zend_object *php_wasm_frameinfo_create_object(zend_class_entry *ce)
{
	php_wasm_frameinfo_t *intern = zend_object_alloc(sizeof(php_wasm_frameinfo_t), ce);
	intern->module_name = NULL;
	intern->func_name = NULL;
	intern->func_index = 0;
	intern->module_offset = 0;
	zend_object_std_init(&intern->std, ce);
	object_properties_init(&intern->std, ce);
	return &intern->std;
}

static void php_wasm_frameinfo_free_obj(zend_object *object)
{
	php_wasm_frameinfo_t *intern = php_wasm_frameinfo_from_obj(object);
	if (intern->module_name) {
		zend_string_release(intern->module_name);
		intern->module_name = NULL;
	}
	if (intern->func_name) {
		zend_string_release(intern->func_name);
		intern->func_name = NULL;
	}
	zend_object_std_dtor(&intern->std);
}

PHP_METHOD(Wasm_FrameInfo, getModuleName)
{
	ZEND_PARSE_PARAMETERS_NONE();

	php_wasm_frameinfo_t *intern = php_wasm_frameinfo_from_obj(Z_OBJ_P(ZEND_THIS));

	if (intern->module_name) {
		RETURN_STR_COPY(intern->module_name);
	}
	RETURN_NULL();
}

PHP_METHOD(Wasm_FrameInfo, getFuncName)
{
	ZEND_PARSE_PARAMETERS_NONE();

	php_wasm_frameinfo_t *intern = php_wasm_frameinfo_from_obj(Z_OBJ_P(ZEND_THIS));

	if (intern->func_name) {
		RETURN_STR_COPY(intern->func_name);
	}
	RETURN_NULL();
}

PHP_METHOD(Wasm_FrameInfo, getFuncIndex)
{
	ZEND_PARSE_PARAMETERS_NONE();

	php_wasm_frameinfo_t *intern = php_wasm_frameinfo_from_obj(Z_OBJ_P(ZEND_THIS));

	RETURN_LONG(intern->func_index);
}

PHP_METHOD(Wasm_FrameInfo, getModuleOffset)
{
	ZEND_PARSE_PARAMETERS_NONE();

	php_wasm_frameinfo_t *intern = php_wasm_frameinfo_from_obj(Z_OBJ_P(ZEND_THIS));

	RETURN_LONG(intern->module_offset);
}

/* ---- FrameInfo arginfo ---- */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_FrameInfo_getModuleName, 0, 0, IS_STRING, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_FrameInfo_getFuncName, 0, 0, IS_STRING, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_FrameInfo_getFuncIndex, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_FrameInfo_getModuleOffset, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

static const zend_function_entry wasm_frameinfo_methods[] = {
	PHP_ME(Wasm_FrameInfo, getModuleName, arginfo_class_Wasm_FrameInfo_getModuleName, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_FrameInfo, getFuncName, arginfo_class_Wasm_FrameInfo_getFuncName, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_FrameInfo, getFuncIndex, arginfo_class_Wasm_FrameInfo_getFuncIndex, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_FrameInfo, getModuleOffset, arginfo_class_Wasm_FrameInfo_getModuleOffset, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* ========================================================================== */
/* Registration                                                               */
/* ========================================================================== */

void php_wasm_register_types(void)
{
	zend_class_entry ce;

	/* FuncType */
	INIT_NS_CLASS_ENTRY(ce, "Wasm", "FuncType", wasm_functype_methods);
	wasm_ce_FuncType = zend_register_internal_class(&ce);
	wasm_ce_FuncType->ce_flags |= ZEND_ACC_FINAL | ZEND_ACC_NOT_SERIALIZABLE;
	wasm_ce_FuncType->create_object = php_wasm_functype_create_object;
	wasm_ce_FuncType->default_object_handlers = &wasm_functype_handlers;
	memcpy(&wasm_functype_handlers, &std_object_handlers, sizeof(zend_object_handlers));
	wasm_functype_handlers.offset = XtOffsetOf(php_wasm_functype_t, std);
	wasm_functype_handlers.free_obj = php_wasm_functype_free_obj;
	wasm_functype_handlers.clone_obj = NULL;

	/* GlobalType */
	INIT_NS_CLASS_ENTRY(ce, "Wasm", "GlobalType", wasm_globaltype_methods);
	wasm_ce_GlobalType = zend_register_internal_class(&ce);
	wasm_ce_GlobalType->ce_flags |= ZEND_ACC_FINAL | ZEND_ACC_NOT_SERIALIZABLE;
	wasm_ce_GlobalType->create_object = php_wasm_globaltype_create_object;
	wasm_ce_GlobalType->default_object_handlers = &wasm_globaltype_handlers;
	memcpy(&wasm_globaltype_handlers, &std_object_handlers, sizeof(zend_object_handlers));
	wasm_globaltype_handlers.offset = XtOffsetOf(php_wasm_globaltype_t, std);
	wasm_globaltype_handlers.free_obj = php_wasm_globaltype_free_obj;
	wasm_globaltype_handlers.clone_obj = NULL;

	/* FrameInfo */
	INIT_NS_CLASS_ENTRY(ce, "Wasm", "FrameInfo", wasm_frameinfo_methods);
	wasm_ce_FrameInfo = zend_register_internal_class(&ce);
	wasm_ce_FrameInfo->ce_flags |= ZEND_ACC_FINAL | ZEND_ACC_NOT_SERIALIZABLE;
	wasm_ce_FrameInfo->create_object = php_wasm_frameinfo_create_object;
	wasm_ce_FrameInfo->default_object_handlers = &wasm_frameinfo_handlers;
	memcpy(&wasm_frameinfo_handlers, &std_object_handlers, sizeof(zend_object_handlers));
	wasm_frameinfo_handlers.offset = XtOffsetOf(php_wasm_frameinfo_t, std);
	wasm_frameinfo_handlers.free_obj = php_wasm_frameinfo_free_obj;
	wasm_frameinfo_handlers.clone_obj = NULL;
}
