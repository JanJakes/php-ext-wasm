#include "php_wasm.h"
#include <Zend/zend_exceptions.h>
#include <wasmtime.h>

zend_class_entry *wasm_ce_Exception;
zend_class_entry *wasm_ce_CompileException;
zend_class_entry *wasm_ce_LinkException;
zend_class_entry *wasm_ce_TrapException;
zend_class_entry *wasm_ce_ResourceLimitException;

/* {{{ TrapException methods */

PHP_METHOD(Wasm_TrapException, getTrapCode)
{
	zval rv;

	ZEND_PARSE_PARAMETERS_NONE();

	zval *prop = zend_read_property(wasm_ce_TrapException, Z_OBJ_P(ZEND_THIS),
		"trapCode", sizeof("trapCode") - 1, 1, &rv);
	RETURN_COPY(prop);
}

PHP_METHOD(Wasm_TrapException, getWasmTrace)
{
	zval rv;

	ZEND_PARSE_PARAMETERS_NONE();

	zval *prop = zend_read_property(wasm_ce_TrapException, Z_OBJ_P(ZEND_THIS),
		"wasmTrace", sizeof("wasmTrace") - 1, 1, &rv);
	RETURN_COPY(prop);
}

/* }}} */

/* {{{ Arginfo */

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_Wasm_TrapException_getTrapCode, 0, 0, Wasm\\TrapCode, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_TrapException_getWasmTrace, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

static const zend_function_entry wasm_trap_exception_methods[] = {
	PHP_ME(Wasm_TrapException, getTrapCode, arginfo_class_Wasm_TrapException_getTrapCode, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_TrapException, getWasmTrace, arginfo_class_Wasm_TrapException_getWasmTrace, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* }}} */

void php_wasm_register_exceptions(void)
{
	zend_class_entry ce;

	/* Wasm\Exception extends \Exception */
	INIT_NS_CLASS_ENTRY(ce, "Wasm", "Exception", NULL);
	wasm_ce_Exception = zend_register_internal_class_ex(&ce, zend_ce_exception);

	/* Wasm\CompileException extends Wasm\Exception */
	INIT_NS_CLASS_ENTRY(ce, "Wasm", "CompileException", NULL);
	wasm_ce_CompileException = zend_register_internal_class_ex(&ce, wasm_ce_Exception);

	/* Wasm\LinkException extends Wasm\Exception */
	INIT_NS_CLASS_ENTRY(ce, "Wasm", "LinkException", NULL);
	wasm_ce_LinkException = zend_register_internal_class_ex(&ce, wasm_ce_Exception);

	/* Wasm\TrapException extends Wasm\Exception */
	INIT_NS_CLASS_ENTRY(ce, "Wasm", "TrapException", wasm_trap_exception_methods);
	wasm_ce_TrapException = zend_register_internal_class_ex(&ce, wasm_ce_Exception);

	/* Declare protected properties for TrapException */
	zval default_val;

	zend_string *prop_trap_code = zend_string_init_interned("trapCode", sizeof("trapCode") - 1, 1);
	ZVAL_NULL(&default_val);
	zend_declare_property_ex(wasm_ce_TrapException, prop_trap_code, &default_val, ZEND_ACC_PROTECTED, NULL);
	zend_string_release(prop_trap_code);

	zend_string *prop_wasm_trace = zend_string_init_interned("wasmTrace", sizeof("wasmTrace") - 1, 1);
	ZVAL_NULL(&default_val);
	zend_declare_property_ex(wasm_ce_TrapException, prop_wasm_trace, &default_val, ZEND_ACC_PROTECTED, NULL);
	zend_string_release(prop_wasm_trace);

	/* Wasm\ResourceLimitException extends Wasm\TrapException */
	INIT_NS_CLASS_ENTRY(ce, "Wasm", "ResourceLimitException", NULL);
	wasm_ce_ResourceLimitException = zend_register_internal_class_ex(&ce, wasm_ce_TrapException);
}

void php_wasm_throw_trap(wasm_trap_t *trap)
{
	wasm_message_t msg;
	wasm_trap_message(trap, &msg);
	zend_throw_exception_ex(wasm_ce_TrapException, 0, "%.*s", (int)msg.size, msg.data);
	wasm_byte_vec_delete(&msg);
	wasm_trap_delete(trap);
}
