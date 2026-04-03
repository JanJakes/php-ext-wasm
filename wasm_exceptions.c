#include "php_wasm.h"
#include <Zend/zend_enum.h>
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

static const char *php_wasm_trap_code_name(wasmtime_trap_code_t code)
{
	switch (code) {
		case WASMTIME_TRAP_CODE_STACK_OVERFLOW:           return "StackOverflow";
		case WASMTIME_TRAP_CODE_MEMORY_OUT_OF_BOUNDS:     return "MemoryOutOfBounds";
		case WASMTIME_TRAP_CODE_HEAP_MISALIGNED:          return "HeapMisaligned";
		case WASMTIME_TRAP_CODE_TABLE_OUT_OF_BOUNDS:      return "TableOutOfBounds";
		case WASMTIME_TRAP_CODE_INDIRECT_CALL_TO_NULL:    return "IndirectCallToNull";
		case WASMTIME_TRAP_CODE_BAD_SIGNATURE:            return "BadSignature";
		case WASMTIME_TRAP_CODE_INTEGER_OVERFLOW:         return "IntegerOverflow";
		case WASMTIME_TRAP_CODE_INTEGER_DIVISION_BY_ZERO: return "IntegerDivisionByZero";
		case WASMTIME_TRAP_CODE_BAD_CONVERSION_TO_INTEGER: return "BadConversionToInteger";
		case WASMTIME_TRAP_CODE_UNREACHABLE_CODE_REACHED: return "UnreachableCodeReached";
		case WASMTIME_TRAP_CODE_INTERRUPT:                return "Interrupt";
		case WASMTIME_TRAP_CODE_OUT_OF_FUEL:                    return "OutOfFuel";
		case WASMTIME_TRAP_CODE_ATOMIC_WAIT_NON_SHARED_MEMORY: return "AtomicWaitNonSharedMemory";
		case WASMTIME_TRAP_CODE_NULL_REFERENCE:                 return "NullReference";
		case WASMTIME_TRAP_CODE_ARRAY_OUT_OF_BOUNDS:            return "ArrayOutOfBounds";
		case WASMTIME_TRAP_CODE_ALLOCATION_TOO_LARGE:           return "AllocationTooLarge";
		case WASMTIME_TRAP_CODE_CAST_FAILURE:                   return "CastFailure";
		default:                                                return NULL;
	}
}

void php_wasm_throw_trap(wasm_trap_t *trap)
{
	/* Extract message */
	wasm_message_t msg;
	wasm_trap_message(trap, &msg);
	size_t msg_len = msg.size > 0 && msg.data[msg.size - 1] == '\0'
		? msg.size - 1 : msg.size;

	/* Extract trap code */
	wasmtime_trap_code_t code;
	bool has_code = wasmtime_trap_code(trap, &code);

	/* Choose exception class: resource limits get their own subclass */
	zend_class_entry *ce = wasm_ce_TrapException;
	if (has_code && (code == WASMTIME_TRAP_CODE_OUT_OF_FUEL
		|| code == WASMTIME_TRAP_CODE_INTERRUPT)) {
		ce = wasm_ce_ResourceLimitException;
	}

	/* Create exception object */
	zval exception;
	object_init_ex(&exception, ce);
	zend_update_property_stringl(zend_ce_exception, Z_OBJ(exception),
		"message", sizeof("message") - 1, msg.data, msg_len);
	wasm_byte_vec_delete(&msg);

	/* Set trapCode property */
	if (has_code) {
		const char *case_name = php_wasm_trap_code_name(code);
		if (case_name) {
			zend_object *enum_case = zend_enum_get_case_cstr(wasm_ce_TrapCode, case_name);
			if (enum_case) {
				zval tc;
				ZVAL_OBJ_COPY(&tc, enum_case);
				zend_update_property(ce, Z_OBJ(exception),
					"trapCode", sizeof("trapCode") - 1, &tc);
				zval_ptr_dtor(&tc);
			}
		}
	}

	/* Build WASM stack trace */
	wasm_frame_vec_t trace;
	wasm_trap_trace(trap, &trace);

	zval trace_array;
	array_init_size(&trace_array, trace.size);

	for (size_t i = 0; i < trace.size; i++) {
		wasm_frame_t *frame = trace.data[i];

		zval frame_zval;
		object_init_ex(&frame_zval, wasm_ce_FrameInfo);
		php_wasm_frameinfo_t *fi = php_wasm_frameinfo_from_obj(Z_OBJ(frame_zval));

		fi->func_index = wasm_frame_func_index(frame);
		fi->module_offset = wasm_frame_module_offset(frame);

		const wasm_name_t *func_name = wasmtime_frame_func_name(frame);
		if (func_name && func_name->size > 0) {
			fi->func_name = zend_string_init(func_name->data, func_name->size, 0);
		}

		const wasm_name_t *module_name = wasmtime_frame_module_name(frame);
		if (module_name && module_name->size > 0) {
			fi->module_name = zend_string_init(module_name->data, module_name->size, 0);
		}

		add_next_index_zval(&trace_array, &frame_zval);
	}

	zend_update_property(ce, Z_OBJ(exception),
		"wasmTrace", sizeof("wasmTrace") - 1, &trace_array);
	zval_ptr_dtor(&trace_array);

	wasm_frame_vec_delete(&trace);
	wasm_trap_delete(trap);

	zend_throw_exception_object(&exception);
}
