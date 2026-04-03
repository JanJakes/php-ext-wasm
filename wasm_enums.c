#include "php_wasm.h"
#include <Zend/zend_enum.h>

zend_class_entry *wasm_ce_ValType;
zend_class_entry *wasm_ce_OptLevel;
zend_class_entry *wasm_ce_TrapCode;
zend_class_entry *wasm_ce_WasiDirPerms;
zend_class_entry *wasm_ce_WasiFilePerms;

static void register_enum_case_long(zend_class_entry *ce, const char *name, zend_long value)
{
	zval case_val;
	ZVAL_LONG(&case_val, value);
	zend_enum_add_case_cstr(ce, name, &case_val);
}

void php_wasm_register_enums(void)
{
	/* Wasm\ValType */
	wasm_ce_ValType = zend_register_internal_enum("Wasm\\ValType", IS_LONG, NULL);
	register_enum_case_long(wasm_ce_ValType, "I32", 0);
	register_enum_case_long(wasm_ce_ValType, "I64", 1);
	register_enum_case_long(wasm_ce_ValType, "F32", 2);
	register_enum_case_long(wasm_ce_ValType, "F64", 3);
	register_enum_case_long(wasm_ce_ValType, "FuncRef", 4);
	register_enum_case_long(wasm_ce_ValType, "ExternRef", 5);

	/* Wasm\OptLevel */
	wasm_ce_OptLevel = zend_register_internal_enum("Wasm\\OptLevel", IS_LONG, NULL);
	register_enum_case_long(wasm_ce_OptLevel, "None", 0);
	register_enum_case_long(wasm_ce_OptLevel, "Speed", 1);
	register_enum_case_long(wasm_ce_OptLevel, "SpeedAndSize", 2);

	/* Wasm\TrapCode */
	wasm_ce_TrapCode = zend_register_internal_enum("Wasm\\TrapCode", IS_LONG, NULL);
	register_enum_case_long(wasm_ce_TrapCode, "StackOverflow", 0);
	register_enum_case_long(wasm_ce_TrapCode, "MemoryOutOfBounds", 1);
	register_enum_case_long(wasm_ce_TrapCode, "HeapMisaligned", 2);
	register_enum_case_long(wasm_ce_TrapCode, "TableOutOfBounds", 3);
	register_enum_case_long(wasm_ce_TrapCode, "IndirectCallToNull", 4);
	register_enum_case_long(wasm_ce_TrapCode, "BadSignature", 5);
	register_enum_case_long(wasm_ce_TrapCode, "IntegerOverflow", 6);
	register_enum_case_long(wasm_ce_TrapCode, "IntegerDivisionByZero", 7);
	register_enum_case_long(wasm_ce_TrapCode, "BadConversionToInteger", 8);
	register_enum_case_long(wasm_ce_TrapCode, "UnreachableCodeReached", 9);
	register_enum_case_long(wasm_ce_TrapCode, "Interrupt", 10);
	register_enum_case_long(wasm_ce_TrapCode, "OutOfFuel", 11);
	register_enum_case_long(wasm_ce_TrapCode, "AtomicWaitNonSharedMemory", 12);
	register_enum_case_long(wasm_ce_TrapCode, "NullReference", 13);
	register_enum_case_long(wasm_ce_TrapCode, "ArrayOutOfBounds", 14);
	register_enum_case_long(wasm_ce_TrapCode, "AllocationTooLarge", 15);
	register_enum_case_long(wasm_ce_TrapCode, "CastFailure", 16);

	/* Wasm\WasiDirPerms */
	wasm_ce_WasiDirPerms = zend_register_internal_enum("Wasm\\WasiDirPerms", IS_LONG, NULL);
	register_enum_case_long(wasm_ce_WasiDirPerms, "Read", 1);
	register_enum_case_long(wasm_ce_WasiDirPerms, "MutateDirectory", 2);
	register_enum_case_long(wasm_ce_WasiDirPerms, "All", 3);

	/* Wasm\WasiFilePerms */
	wasm_ce_WasiFilePerms = zend_register_internal_enum("Wasm\\WasiFilePerms", IS_LONG, NULL);
	register_enum_case_long(wasm_ce_WasiFilePerms, "Read", 1);
	register_enum_case_long(wasm_ce_WasiFilePerms, "Write", 2);
	register_enum_case_long(wasm_ce_WasiFilePerms, "All", 3);
}
