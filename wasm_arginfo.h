/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 30e042b9841427c56e5a30a904bd2adaaeae8f8d */

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_Wasm_TrapException_getTrapCode, 0, 0, Wasm\\TrapCode, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_TrapException_getWasmTrace, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Wasm_FuncType___construct, 0, 0, 2)
	ZEND_ARG_TYPE_INFO(0, params, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, results, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_Wasm_FuncType_getParams arginfo_class_Wasm_TrapException_getWasmTrace

#define arginfo_class_Wasm_FuncType_getResults arginfo_class_Wasm_TrapException_getWasmTrace

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_Wasm_GlobalType_getValType, 0, 0, Wasm\\ValType, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_GlobalType_isMutable, 0, 0, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_FrameInfo_getModuleName, 0, 0, IS_STRING, 1)
ZEND_END_ARG_INFO()

#define arginfo_class_Wasm_FrameInfo_getFuncName arginfo_class_Wasm_FrameInfo_getModuleName

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_FrameInfo_getFuncIndex, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_Wasm_FrameInfo_getModuleOffset arginfo_class_Wasm_FrameInfo_getFuncIndex

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Wasm_Config___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Config_setCraneliftOptLevel, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, level, Wasm\\OptLevel, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Config_setConsumeFuel, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, enable, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_Wasm_Config_setEpochInterruption arginfo_class_Wasm_Config_setConsumeFuel

#define arginfo_class_Wasm_Config_setWasmSIMD arginfo_class_Wasm_Config_setConsumeFuel

#define arginfo_class_Wasm_Config_setWasmThreads arginfo_class_Wasm_Config_setConsumeFuel

#define arginfo_class_Wasm_Config_setWasmMemory64 arginfo_class_Wasm_Config_setConsumeFuel

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Wasm_Engine___construct, 0, 0, 0)
	ZEND_ARG_OBJ_INFO_WITH_DEFAULT_VALUE(0, config, Wasm\\Config, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Engine_incrementEpoch, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Wasm_Module___construct, 0, 0, 2)
	ZEND_ARG_OBJ_INFO(0, engine, Wasm\\Engine, 0)
	ZEND_ARG_TYPE_INFO(0, wasm, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_Wasm_Module_fromFile, 0, 2, Wasm\\Module, 0)
	ZEND_ARG_OBJ_INFO(0, engine, Wasm\\Engine, 0)
	ZEND_ARG_TYPE_INFO(0, path, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_Wasm_Module_fromWat, 0, 2, Wasm\\Module, 0)
	ZEND_ARG_OBJ_INFO(0, engine, Wasm\\Engine, 0)
	ZEND_ARG_TYPE_INFO(0, wat, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Module_serialize, 0, 0, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Module_serializeToFile, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, path, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_Wasm_Module_deserialize, 0, 2, Wasm\\Module, 0)
	ZEND_ARG_OBJ_INFO(0, engine, Wasm\\Engine, 0)
	ZEND_ARG_TYPE_INFO(0, bytes, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_Wasm_Module_deserializeFromFile arginfo_class_Wasm_Module_fromFile

#define arginfo_class_Wasm_Module_exports arginfo_class_Wasm_TrapException_getWasmTrace

#define arginfo_class_Wasm_Module_imports arginfo_class_Wasm_TrapException_getWasmTrace

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Wasm_Store___construct, 0, 0, 1)
	ZEND_ARG_OBJ_INFO(0, engine, Wasm\\Engine, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Store_setFuel, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, fuel, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_Wasm_Store_getFuel arginfo_class_Wasm_FrameInfo_getFuncIndex

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Store_setEpochDeadline, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, ticksBeyondCurrent, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Store_setLimits, 0, 0, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, memory, IS_LONG, 1, "null")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, tableElements, IS_LONG, 1, "null")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, instances, IS_LONG, 1, "null")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, tables, IS_LONG, 1, "null")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, memories, IS_LONG, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Store_setWasi, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, wasi, Wasm\\WasiConfig, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_Wasm_Linker___construct arginfo_class_Wasm_Store___construct

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Linker_defineFunc, 0, 4, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, module, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, type, Wasm\\FuncType, 0)
	ZEND_ARG_OBJ_INFO(0, callback, Closure, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_Wasm_Linker_defineWasi arginfo_class_Wasm_Engine_incrementEpoch

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_Wasm_Linker_instantiate, 0, 2, Wasm\\Instance, 0)
	ZEND_ARG_OBJ_INFO(0, store, Wasm\\Store, 0)
	ZEND_ARG_OBJ_INFO(0, module, Wasm\\Module, 0)
ZEND_END_ARG_INFO()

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

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Func_call, 0, 0, IS_MIXED, 0)
	ZEND_ARG_VARIADIC_TYPE_INFO(0, args, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_Wasm_Func_getType, 0, 0, Wasm\\FuncType, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Memory_read, 0, 2, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, offset, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, length, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Memory_write, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, offset, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, data, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Memory_readI32, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, offset, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Memory_writeI32, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, offset, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_Wasm_Memory_readI64 arginfo_class_Wasm_Memory_readI32

#define arginfo_class_Wasm_Memory_writeI64 arginfo_class_Wasm_Memory_writeI32

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Memory_readF32, 0, 1, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, offset, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Memory_writeF32, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, offset, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_Wasm_Memory_readF64 arginfo_class_Wasm_Memory_readF32

#define arginfo_class_Wasm_Memory_writeF64 arginfo_class_Wasm_Memory_writeF32

#define arginfo_class_Wasm_Memory_size arginfo_class_Wasm_FrameInfo_getFuncIndex

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Memory_grow, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, deltaPages, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Table_get, 0, 1, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, index, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Table_set, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, index, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_MIXED, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_Wasm_Table_size arginfo_class_Wasm_FrameInfo_getFuncIndex

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Table_grow, 0, 2, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, delta, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, init, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Global__get, 0, 0, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Global__set, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_Wasm_Global__getType, 0, 0, Wasm\\GlobalType, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_TYPE_MASK_EX(arginfo_class_Wasm_Caller_getExport, 0, 1, Wasm\\Func|Wasm\\Memory|Wasm\\Table|Wasm\\Global_, MAY_BE_NULL)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_Wasm_WasiConfig___construct arginfo_class_Wasm_Config___construct

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_WasiConfig_setArgv, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, args, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_WasiConfig_setEnv, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, env, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_WasiConfig_setStdinBytes, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, data, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_Wasm_WasiConfig_inheritStdin arginfo_class_Wasm_Engine_incrementEpoch

#define arginfo_class_Wasm_WasiConfig_inheritStdout arginfo_class_Wasm_Engine_incrementEpoch

#define arginfo_class_Wasm_WasiConfig_inheritStderr arginfo_class_Wasm_Engine_incrementEpoch

#define arginfo_class_Wasm_WasiConfig_setStdoutFile arginfo_class_Wasm_Module_serializeToFile

#define arginfo_class_Wasm_WasiConfig_setStderrFile arginfo_class_Wasm_Module_serializeToFile

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_WasiConfig_preopenDir, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, hostPath, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, guestPath, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO_WITH_DEFAULT_VALUE(0, dirPerms, Wasm\\WasiDirPerms, 0, "Wasm\\WasiDirPerms::Read")
	ZEND_ARG_OBJ_INFO_WITH_DEFAULT_VALUE(0, filePerms, Wasm\\WasiFilePerms, 0, "Wasm\\WasiFilePerms::Read")
ZEND_END_ARG_INFO()

ZEND_METHOD(Wasm_TrapException, getTrapCode);
ZEND_METHOD(Wasm_TrapException, getWasmTrace);
ZEND_METHOD(Wasm_FuncType, __construct);
ZEND_METHOD(Wasm_FuncType, getParams);
ZEND_METHOD(Wasm_FuncType, getResults);
ZEND_METHOD(Wasm_GlobalType, getValType);
ZEND_METHOD(Wasm_GlobalType, isMutable);
ZEND_METHOD(Wasm_FrameInfo, getModuleName);
ZEND_METHOD(Wasm_FrameInfo, getFuncName);
ZEND_METHOD(Wasm_FrameInfo, getFuncIndex);
ZEND_METHOD(Wasm_FrameInfo, getModuleOffset);
ZEND_METHOD(Wasm_Config, __construct);
ZEND_METHOD(Wasm_Config, setCraneliftOptLevel);
ZEND_METHOD(Wasm_Config, setConsumeFuel);
ZEND_METHOD(Wasm_Config, setEpochInterruption);
ZEND_METHOD(Wasm_Config, setWasmSIMD);
ZEND_METHOD(Wasm_Config, setWasmThreads);
ZEND_METHOD(Wasm_Config, setWasmMemory64);
ZEND_METHOD(Wasm_Engine, __construct);
ZEND_METHOD(Wasm_Engine, incrementEpoch);
ZEND_METHOD(Wasm_Module, __construct);
ZEND_METHOD(Wasm_Module, fromFile);
ZEND_METHOD(Wasm_Module, fromWat);
ZEND_METHOD(Wasm_Module, serialize);
ZEND_METHOD(Wasm_Module, serializeToFile);
ZEND_METHOD(Wasm_Module, deserialize);
ZEND_METHOD(Wasm_Module, deserializeFromFile);
ZEND_METHOD(Wasm_Module, exports);
ZEND_METHOD(Wasm_Module, imports);
ZEND_METHOD(Wasm_Store, __construct);
ZEND_METHOD(Wasm_Store, setFuel);
ZEND_METHOD(Wasm_Store, getFuel);
ZEND_METHOD(Wasm_Store, setEpochDeadline);
ZEND_METHOD(Wasm_Store, setLimits);
ZEND_METHOD(Wasm_Store, setWasi);
ZEND_METHOD(Wasm_Linker, __construct);
ZEND_METHOD(Wasm_Linker, defineFunc);
ZEND_METHOD(Wasm_Linker, defineWasi);
ZEND_METHOD(Wasm_Linker, instantiate);
ZEND_METHOD(Wasm_Instance, getFunc);
ZEND_METHOD(Wasm_Instance, getMemory);
ZEND_METHOD(Wasm_Instance, getTable);
ZEND_METHOD(Wasm_Instance, getGlobal);
ZEND_METHOD(Wasm_Func, call);
ZEND_METHOD(Wasm_Func, getType);
ZEND_METHOD(Wasm_Memory, read);
ZEND_METHOD(Wasm_Memory, write);
ZEND_METHOD(Wasm_Memory, readI32);
ZEND_METHOD(Wasm_Memory, writeI32);
ZEND_METHOD(Wasm_Memory, readI64);
ZEND_METHOD(Wasm_Memory, writeI64);
ZEND_METHOD(Wasm_Memory, readF32);
ZEND_METHOD(Wasm_Memory, writeF32);
ZEND_METHOD(Wasm_Memory, readF64);
ZEND_METHOD(Wasm_Memory, writeF64);
ZEND_METHOD(Wasm_Memory, size);
ZEND_METHOD(Wasm_Memory, grow);
ZEND_METHOD(Wasm_Table, get);
ZEND_METHOD(Wasm_Table, set);
ZEND_METHOD(Wasm_Table, size);
ZEND_METHOD(Wasm_Table, grow);
ZEND_METHOD(Wasm_Global_, get);
ZEND_METHOD(Wasm_Global_, set);
ZEND_METHOD(Wasm_Global_, getType);
ZEND_METHOD(Wasm_Caller, getExport);
ZEND_METHOD(Wasm_WasiConfig, __construct);
ZEND_METHOD(Wasm_WasiConfig, setArgv);
ZEND_METHOD(Wasm_WasiConfig, setEnv);
ZEND_METHOD(Wasm_WasiConfig, setStdinBytes);
ZEND_METHOD(Wasm_WasiConfig, inheritStdin);
ZEND_METHOD(Wasm_WasiConfig, inheritStdout);
ZEND_METHOD(Wasm_WasiConfig, inheritStderr);
ZEND_METHOD(Wasm_WasiConfig, setStdoutFile);
ZEND_METHOD(Wasm_WasiConfig, setStderrFile);
ZEND_METHOD(Wasm_WasiConfig, preopenDir);

static const zend_function_entry class_Wasm_TrapException_methods[] = {
	ZEND_ME(Wasm_TrapException, getTrapCode, arginfo_class_Wasm_TrapException_getTrapCode, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_TrapException, getWasmTrace, arginfo_class_Wasm_TrapException_getWasmTrace, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_Wasm_FuncType_methods[] = {
	ZEND_ME(Wasm_FuncType, __construct, arginfo_class_Wasm_FuncType___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_FuncType, getParams, arginfo_class_Wasm_FuncType_getParams, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_FuncType, getResults, arginfo_class_Wasm_FuncType_getResults, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_Wasm_GlobalType_methods[] = {
	ZEND_ME(Wasm_GlobalType, getValType, arginfo_class_Wasm_GlobalType_getValType, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_GlobalType, isMutable, arginfo_class_Wasm_GlobalType_isMutable, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_Wasm_FrameInfo_methods[] = {
	ZEND_ME(Wasm_FrameInfo, getModuleName, arginfo_class_Wasm_FrameInfo_getModuleName, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_FrameInfo, getFuncName, arginfo_class_Wasm_FrameInfo_getFuncName, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_FrameInfo, getFuncIndex, arginfo_class_Wasm_FrameInfo_getFuncIndex, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_FrameInfo, getModuleOffset, arginfo_class_Wasm_FrameInfo_getModuleOffset, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_Wasm_Config_methods[] = {
	ZEND_ME(Wasm_Config, __construct, arginfo_class_Wasm_Config___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Config, setCraneliftOptLevel, arginfo_class_Wasm_Config_setCraneliftOptLevel, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Config, setConsumeFuel, arginfo_class_Wasm_Config_setConsumeFuel, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Config, setEpochInterruption, arginfo_class_Wasm_Config_setEpochInterruption, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Config, setWasmSIMD, arginfo_class_Wasm_Config_setWasmSIMD, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Config, setWasmThreads, arginfo_class_Wasm_Config_setWasmThreads, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Config, setWasmMemory64, arginfo_class_Wasm_Config_setWasmMemory64, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_Wasm_Engine_methods[] = {
	ZEND_ME(Wasm_Engine, __construct, arginfo_class_Wasm_Engine___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Engine, incrementEpoch, arginfo_class_Wasm_Engine_incrementEpoch, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_Wasm_Module_methods[] = {
	ZEND_ME(Wasm_Module, __construct, arginfo_class_Wasm_Module___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Module, fromFile, arginfo_class_Wasm_Module_fromFile, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(Wasm_Module, fromWat, arginfo_class_Wasm_Module_fromWat, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(Wasm_Module, serialize, arginfo_class_Wasm_Module_serialize, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Module, serializeToFile, arginfo_class_Wasm_Module_serializeToFile, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Module, deserialize, arginfo_class_Wasm_Module_deserialize, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(Wasm_Module, deserializeFromFile, arginfo_class_Wasm_Module_deserializeFromFile, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(Wasm_Module, exports, arginfo_class_Wasm_Module_exports, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Module, imports, arginfo_class_Wasm_Module_imports, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_Wasm_Store_methods[] = {
	ZEND_ME(Wasm_Store, __construct, arginfo_class_Wasm_Store___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Store, setFuel, arginfo_class_Wasm_Store_setFuel, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Store, getFuel, arginfo_class_Wasm_Store_getFuel, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Store, setEpochDeadline, arginfo_class_Wasm_Store_setEpochDeadline, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Store, setLimits, arginfo_class_Wasm_Store_setLimits, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Store, setWasi, arginfo_class_Wasm_Store_setWasi, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_Wasm_Linker_methods[] = {
	ZEND_ME(Wasm_Linker, __construct, arginfo_class_Wasm_Linker___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Linker, defineFunc, arginfo_class_Wasm_Linker_defineFunc, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Linker, defineWasi, arginfo_class_Wasm_Linker_defineWasi, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Linker, instantiate, arginfo_class_Wasm_Linker_instantiate, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_Wasm_Instance_methods[] = {
	ZEND_ME(Wasm_Instance, getFunc, arginfo_class_Wasm_Instance_getFunc, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Instance, getMemory, arginfo_class_Wasm_Instance_getMemory, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Instance, getTable, arginfo_class_Wasm_Instance_getTable, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Instance, getGlobal, arginfo_class_Wasm_Instance_getGlobal, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_Wasm_Func_methods[] = {
	ZEND_ME(Wasm_Func, call, arginfo_class_Wasm_Func_call, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Func, getType, arginfo_class_Wasm_Func_getType, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_Wasm_Memory_methods[] = {
	ZEND_ME(Wasm_Memory, read, arginfo_class_Wasm_Memory_read, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Memory, write, arginfo_class_Wasm_Memory_write, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Memory, readI32, arginfo_class_Wasm_Memory_readI32, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Memory, writeI32, arginfo_class_Wasm_Memory_writeI32, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Memory, readI64, arginfo_class_Wasm_Memory_readI64, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Memory, writeI64, arginfo_class_Wasm_Memory_writeI64, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Memory, readF32, arginfo_class_Wasm_Memory_readF32, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Memory, writeF32, arginfo_class_Wasm_Memory_writeF32, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Memory, readF64, arginfo_class_Wasm_Memory_readF64, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Memory, writeF64, arginfo_class_Wasm_Memory_writeF64, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Memory, size, arginfo_class_Wasm_Memory_size, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Memory, grow, arginfo_class_Wasm_Memory_grow, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_Wasm_Table_methods[] = {
	ZEND_ME(Wasm_Table, get, arginfo_class_Wasm_Table_get, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Table, set, arginfo_class_Wasm_Table_set, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Table, size, arginfo_class_Wasm_Table_size, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Table, grow, arginfo_class_Wasm_Table_grow, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_Wasm_Global__methods[] = {
	ZEND_ME(Wasm_Global_, get, arginfo_class_Wasm_Global__get, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Global_, set, arginfo_class_Wasm_Global__set, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_Global_, getType, arginfo_class_Wasm_Global__getType, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_Wasm_Caller_methods[] = {
	ZEND_ME(Wasm_Caller, getExport, arginfo_class_Wasm_Caller_getExport, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_Wasm_WasiConfig_methods[] = {
	ZEND_ME(Wasm_WasiConfig, __construct, arginfo_class_Wasm_WasiConfig___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_WasiConfig, setArgv, arginfo_class_Wasm_WasiConfig_setArgv, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_WasiConfig, setEnv, arginfo_class_Wasm_WasiConfig_setEnv, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_WasiConfig, setStdinBytes, arginfo_class_Wasm_WasiConfig_setStdinBytes, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_WasiConfig, inheritStdin, arginfo_class_Wasm_WasiConfig_inheritStdin, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_WasiConfig, inheritStdout, arginfo_class_Wasm_WasiConfig_inheritStdout, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_WasiConfig, inheritStderr, arginfo_class_Wasm_WasiConfig_inheritStderr, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_WasiConfig, setStdoutFile, arginfo_class_Wasm_WasiConfig_setStdoutFile, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_WasiConfig, setStderrFile, arginfo_class_Wasm_WasiConfig_setStderrFile, ZEND_ACC_PUBLIC)
	ZEND_ME(Wasm_WasiConfig, preopenDir, arginfo_class_Wasm_WasiConfig_preopenDir, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static zend_class_entry *register_class_Wasm_ValType(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("Wasm\\ValType", IS_LONG, NULL);

	zval enum_case_I32_value;
	ZVAL_LONG(&enum_case_I32_value, 0);
	zend_enum_add_case_cstr(class_entry, "I32", &enum_case_I32_value);

	zval enum_case_I64_value;
	ZVAL_LONG(&enum_case_I64_value, 1);
	zend_enum_add_case_cstr(class_entry, "I64", &enum_case_I64_value);

	zval enum_case_F32_value;
	ZVAL_LONG(&enum_case_F32_value, 2);
	zend_enum_add_case_cstr(class_entry, "F32", &enum_case_F32_value);

	zval enum_case_F64_value;
	ZVAL_LONG(&enum_case_F64_value, 3);
	zend_enum_add_case_cstr(class_entry, "F64", &enum_case_F64_value);

	zval enum_case_FuncRef_value;
	ZVAL_LONG(&enum_case_FuncRef_value, 4);
	zend_enum_add_case_cstr(class_entry, "FuncRef", &enum_case_FuncRef_value);

	zval enum_case_ExternRef_value;
	ZVAL_LONG(&enum_case_ExternRef_value, 5);
	zend_enum_add_case_cstr(class_entry, "ExternRef", &enum_case_ExternRef_value);

	return class_entry;
}

static zend_class_entry *register_class_Wasm_OptLevel(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("Wasm\\OptLevel", IS_LONG, NULL);

	zval enum_case_None_value;
	ZVAL_LONG(&enum_case_None_value, 0);
	zend_enum_add_case_cstr(class_entry, "None", &enum_case_None_value);

	zval enum_case_Speed_value;
	ZVAL_LONG(&enum_case_Speed_value, 1);
	zend_enum_add_case_cstr(class_entry, "Speed", &enum_case_Speed_value);

	zval enum_case_SpeedAndSize_value;
	ZVAL_LONG(&enum_case_SpeedAndSize_value, 2);
	zend_enum_add_case_cstr(class_entry, "SpeedAndSize", &enum_case_SpeedAndSize_value);

	return class_entry;
}

static zend_class_entry *register_class_Wasm_TrapCode(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("Wasm\\TrapCode", IS_LONG, NULL);

	zval enum_case_StackOverflow_value;
	ZVAL_LONG(&enum_case_StackOverflow_value, 0);
	zend_enum_add_case_cstr(class_entry, "StackOverflow", &enum_case_StackOverflow_value);

	zval enum_case_MemoryOutOfBounds_value;
	ZVAL_LONG(&enum_case_MemoryOutOfBounds_value, 1);
	zend_enum_add_case_cstr(class_entry, "MemoryOutOfBounds", &enum_case_MemoryOutOfBounds_value);

	zval enum_case_HeapMisaligned_value;
	ZVAL_LONG(&enum_case_HeapMisaligned_value, 2);
	zend_enum_add_case_cstr(class_entry, "HeapMisaligned", &enum_case_HeapMisaligned_value);

	zval enum_case_TableOutOfBounds_value;
	ZVAL_LONG(&enum_case_TableOutOfBounds_value, 3);
	zend_enum_add_case_cstr(class_entry, "TableOutOfBounds", &enum_case_TableOutOfBounds_value);

	zval enum_case_IndirectCallToNull_value;
	ZVAL_LONG(&enum_case_IndirectCallToNull_value, 4);
	zend_enum_add_case_cstr(class_entry, "IndirectCallToNull", &enum_case_IndirectCallToNull_value);

	zval enum_case_BadSignature_value;
	ZVAL_LONG(&enum_case_BadSignature_value, 5);
	zend_enum_add_case_cstr(class_entry, "BadSignature", &enum_case_BadSignature_value);

	zval enum_case_IntegerOverflow_value;
	ZVAL_LONG(&enum_case_IntegerOverflow_value, 6);
	zend_enum_add_case_cstr(class_entry, "IntegerOverflow", &enum_case_IntegerOverflow_value);

	zval enum_case_IntegerDivisionByZero_value;
	ZVAL_LONG(&enum_case_IntegerDivisionByZero_value, 7);
	zend_enum_add_case_cstr(class_entry, "IntegerDivisionByZero", &enum_case_IntegerDivisionByZero_value);

	zval enum_case_BadConversionToInteger_value;
	ZVAL_LONG(&enum_case_BadConversionToInteger_value, 8);
	zend_enum_add_case_cstr(class_entry, "BadConversionToInteger", &enum_case_BadConversionToInteger_value);

	zval enum_case_UnreachableCodeReached_value;
	ZVAL_LONG(&enum_case_UnreachableCodeReached_value, 9);
	zend_enum_add_case_cstr(class_entry, "UnreachableCodeReached", &enum_case_UnreachableCodeReached_value);

	zval enum_case_Interrupt_value;
	ZVAL_LONG(&enum_case_Interrupt_value, 10);
	zend_enum_add_case_cstr(class_entry, "Interrupt", &enum_case_Interrupt_value);

	zval enum_case_OutOfFuel_value;
	ZVAL_LONG(&enum_case_OutOfFuel_value, 11);
	zend_enum_add_case_cstr(class_entry, "OutOfFuel", &enum_case_OutOfFuel_value);

	zval enum_case_AtomicWaitNonSharedMemory_value;
	ZVAL_LONG(&enum_case_AtomicWaitNonSharedMemory_value, 12);
	zend_enum_add_case_cstr(class_entry, "AtomicWaitNonSharedMemory", &enum_case_AtomicWaitNonSharedMemory_value);

	zval enum_case_NullReference_value;
	ZVAL_LONG(&enum_case_NullReference_value, 13);
	zend_enum_add_case_cstr(class_entry, "NullReference", &enum_case_NullReference_value);

	zval enum_case_ArrayOutOfBounds_value;
	ZVAL_LONG(&enum_case_ArrayOutOfBounds_value, 14);
	zend_enum_add_case_cstr(class_entry, "ArrayOutOfBounds", &enum_case_ArrayOutOfBounds_value);

	zval enum_case_AllocationTooLarge_value;
	ZVAL_LONG(&enum_case_AllocationTooLarge_value, 15);
	zend_enum_add_case_cstr(class_entry, "AllocationTooLarge", &enum_case_AllocationTooLarge_value);

	zval enum_case_CastFailure_value;
	ZVAL_LONG(&enum_case_CastFailure_value, 16);
	zend_enum_add_case_cstr(class_entry, "CastFailure", &enum_case_CastFailure_value);

	return class_entry;
}

static zend_class_entry *register_class_Wasm_WasiDirPerms(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("Wasm\\WasiDirPerms", IS_LONG, NULL);

	zval enum_case_Read_value;
	ZVAL_LONG(&enum_case_Read_value, 1);
	zend_enum_add_case_cstr(class_entry, "Read", &enum_case_Read_value);

	zval enum_case_MutateDirectory_value;
	ZVAL_LONG(&enum_case_MutateDirectory_value, 2);
	zend_enum_add_case_cstr(class_entry, "MutateDirectory", &enum_case_MutateDirectory_value);

	zval enum_case_All_value;
	ZVAL_LONG(&enum_case_All_value, 3);
	zend_enum_add_case_cstr(class_entry, "All", &enum_case_All_value);

	return class_entry;
}

static zend_class_entry *register_class_Wasm_WasiFilePerms(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("Wasm\\WasiFilePerms", IS_LONG, NULL);

	zval enum_case_Read_value;
	ZVAL_LONG(&enum_case_Read_value, 1);
	zend_enum_add_case_cstr(class_entry, "Read", &enum_case_Read_value);

	zval enum_case_Write_value;
	ZVAL_LONG(&enum_case_Write_value, 2);
	zend_enum_add_case_cstr(class_entry, "Write", &enum_case_Write_value);

	zval enum_case_All_value;
	ZVAL_LONG(&enum_case_All_value, 3);
	zend_enum_add_case_cstr(class_entry, "All", &enum_case_All_value);

	return class_entry;
}

static zend_class_entry *register_class_Wasm_Exception(zend_class_entry *class_entry_Exception)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "Wasm", "Exception", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_Exception, 0);

	return class_entry;
}

static zend_class_entry *register_class_Wasm_CompileException(zend_class_entry *class_entry_Wasm_Exception)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "Wasm", "CompileException", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_Wasm_Exception, 0);

	return class_entry;
}

static zend_class_entry *register_class_Wasm_LinkException(zend_class_entry *class_entry_Wasm_Exception)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "Wasm", "LinkException", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_Wasm_Exception, 0);

	return class_entry;
}

static zend_class_entry *register_class_Wasm_TrapException(zend_class_entry *class_entry_Wasm_Exception)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "Wasm", "TrapException", class_Wasm_TrapException_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_Wasm_Exception, 0);

	return class_entry;
}

static zend_class_entry *register_class_Wasm_ResourceLimitException(zend_class_entry *class_entry_Wasm_TrapException)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "Wasm", "ResourceLimitException", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_Wasm_TrapException, 0);

	return class_entry;
}

static zend_class_entry *register_class_Wasm_FuncType(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "Wasm", "FuncType", class_Wasm_FuncType_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_Wasm_GlobalType(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "Wasm", "GlobalType", class_Wasm_GlobalType_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_Wasm_FrameInfo(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "Wasm", "FrameInfo", class_Wasm_FrameInfo_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_Wasm_Config(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "Wasm", "Config", class_Wasm_Config_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_Wasm_Engine(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "Wasm", "Engine", class_Wasm_Engine_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_Wasm_Module(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "Wasm", "Module", class_Wasm_Module_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_Wasm_Store(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "Wasm", "Store", class_Wasm_Store_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_Wasm_Linker(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "Wasm", "Linker", class_Wasm_Linker_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_Wasm_Instance(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "Wasm", "Instance", class_Wasm_Instance_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_Wasm_Func(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "Wasm", "Func", class_Wasm_Func_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_Wasm_Memory(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "Wasm", "Memory", class_Wasm_Memory_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_Wasm_Table(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "Wasm", "Table", class_Wasm_Table_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_Wasm_Global_(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "Wasm", "Global_", class_Wasm_Global__methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_Wasm_Caller(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "Wasm", "Caller", class_Wasm_Caller_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_Wasm_WasiConfig(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "Wasm", "WasiConfig", class_Wasm_WasiConfig_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}
