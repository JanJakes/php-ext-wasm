#include "php_wasm.h"
#include <Zend/zend_exceptions.h>
#include <wasmtime.h>
#include <string.h>

/* ---- Arginfo ---- */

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

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Memory_readI64, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, offset, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Memory_writeI64, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, offset, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Memory_readF32, 0, 1, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, offset, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Memory_writeF32, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, offset, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Memory_readF64, 0, 1, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, offset, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Memory_writeF64, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, offset, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Memory_size, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Wasm_Memory_grow, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, deltaPages, IS_LONG, 0)
ZEND_END_ARG_INFO()

/* ---- Helpers ---- */

static inline void php_wasm_memory_get_context(
	php_wasm_memory_t *intern,
	wasmtime_context_t **ctx,
	uint8_t **data,
	size_t *data_size)
{
	php_wasm_store_t *store_intern = Z_WASM_STORE_P(&intern->store);
	*ctx = php_wasm_store_context(store_intern);
	*data = wasmtime_memory_data(*ctx, &intern->memory);
	*data_size = wasmtime_memory_data_size(*ctx, &intern->memory);
}

static inline bool php_wasm_memory_check_bounds(zend_long offset, size_t access_size, size_t data_size)
{
	if (offset < 0) {
		return false;
	}
	/* Check for overflow: (size_t)offset + access_size > data_size */
	if ((size_t)offset > data_size - access_size) {
		/* This works when data_size >= access_size. If data_size < access_size, the subtraction
		 * wraps around to a huge number, and any non-negative offset will be greater, so it
		 * correctly returns false. */
		return false;
	}
	return true;
}

/* ---- Methods ---- */

PHP_METHOD(Wasm_Memory, read)
{
	zend_long offset, length;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(offset)
		Z_PARAM_LONG(length)
	ZEND_PARSE_PARAMETERS_END();

	if (length < 0) {
		zend_throw_exception(wasm_ce_Exception, "Memory access out of bounds", 0);
		RETURN_THROWS();
	}

	php_wasm_memory_t *intern = php_wasm_memory_from_obj(Z_OBJ_P(ZEND_THIS));
	WASM_CHECK_INITIALIZED(intern, store, "Wasm\\Memory");
	wasmtime_context_t *ctx;
	uint8_t *data;
	size_t data_size;
	php_wasm_memory_get_context(intern, &ctx, &data, &data_size);

	if (!php_wasm_memory_check_bounds(offset, (size_t)length, data_size)) {
		zend_throw_exception(wasm_ce_Exception, "Memory access out of bounds", 0);
		RETURN_THROWS();
	}

	RETURN_STRINGL((char *)(data + offset), (size_t)length);
}

PHP_METHOD(Wasm_Memory, write)
{
	zend_long offset;
	zend_string *data_str;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(offset)
		Z_PARAM_STR(data_str)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_memory_t *intern = php_wasm_memory_from_obj(Z_OBJ_P(ZEND_THIS));
	WASM_CHECK_INITIALIZED(intern, store, "Wasm\\Memory");
	wasmtime_context_t *ctx;
	uint8_t *data;
	size_t data_size;
	php_wasm_memory_get_context(intern, &ctx, &data, &data_size);

	if (!php_wasm_memory_check_bounds(offset, ZSTR_LEN(data_str), data_size)) {
		zend_throw_exception(wasm_ce_Exception, "Memory access out of bounds", 0);
		RETURN_THROWS();
	}

	memcpy(data + offset, ZSTR_VAL(data_str), ZSTR_LEN(data_str));
}

PHP_METHOD(Wasm_Memory, readI32)
{
	zend_long offset;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(offset)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_memory_t *intern = php_wasm_memory_from_obj(Z_OBJ_P(ZEND_THIS));
	WASM_CHECK_INITIALIZED(intern, store, "Wasm\\Memory");
	wasmtime_context_t *ctx;
	uint8_t *data;
	size_t data_size;
	php_wasm_memory_get_context(intern, &ctx, &data, &data_size);

	if (!php_wasm_memory_check_bounds(offset, sizeof(int32_t), data_size)) {
		zend_throw_exception(wasm_ce_Exception, "Memory access out of bounds", 0);
		RETURN_THROWS();
	}

	int32_t val;
	memcpy(&val, data + offset, sizeof(int32_t));
	RETURN_LONG(val);
}

PHP_METHOD(Wasm_Memory, writeI32)
{
	zend_long offset, value;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(offset)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_memory_t *intern = php_wasm_memory_from_obj(Z_OBJ_P(ZEND_THIS));
	WASM_CHECK_INITIALIZED(intern, store, "Wasm\\Memory");
	wasmtime_context_t *ctx;
	uint8_t *data;
	size_t data_size;
	php_wasm_memory_get_context(intern, &ctx, &data, &data_size);

	if (!php_wasm_memory_check_bounds(offset, sizeof(int32_t), data_size)) {
		zend_throw_exception(wasm_ce_Exception, "Memory access out of bounds", 0);
		RETURN_THROWS();
	}

	int32_t val = (int32_t)value;
	memcpy(data + offset, &val, sizeof(int32_t));
}

PHP_METHOD(Wasm_Memory, readI64)
{
	zend_long offset;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(offset)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_memory_t *intern = php_wasm_memory_from_obj(Z_OBJ_P(ZEND_THIS));
	WASM_CHECK_INITIALIZED(intern, store, "Wasm\\Memory");
	wasmtime_context_t *ctx;
	uint8_t *data;
	size_t data_size;
	php_wasm_memory_get_context(intern, &ctx, &data, &data_size);

	if (!php_wasm_memory_check_bounds(offset, sizeof(int64_t), data_size)) {
		zend_throw_exception(wasm_ce_Exception, "Memory access out of bounds", 0);
		RETURN_THROWS();
	}

	int64_t val;
	memcpy(&val, data + offset, sizeof(int64_t));
	RETURN_LONG((zend_long)val);
}

PHP_METHOD(Wasm_Memory, writeI64)
{
	zend_long offset, value;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(offset)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_memory_t *intern = php_wasm_memory_from_obj(Z_OBJ_P(ZEND_THIS));
	WASM_CHECK_INITIALIZED(intern, store, "Wasm\\Memory");
	wasmtime_context_t *ctx;
	uint8_t *data;
	size_t data_size;
	php_wasm_memory_get_context(intern, &ctx, &data, &data_size);

	if (!php_wasm_memory_check_bounds(offset, sizeof(int64_t), data_size)) {
		zend_throw_exception(wasm_ce_Exception, "Memory access out of bounds", 0);
		RETURN_THROWS();
	}

	int64_t val = (int64_t)value;
	memcpy(data + offset, &val, sizeof(int64_t));
}

PHP_METHOD(Wasm_Memory, readF32)
{
	zend_long offset;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(offset)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_memory_t *intern = php_wasm_memory_from_obj(Z_OBJ_P(ZEND_THIS));
	WASM_CHECK_INITIALIZED(intern, store, "Wasm\\Memory");
	wasmtime_context_t *ctx;
	uint8_t *data;
	size_t data_size;
	php_wasm_memory_get_context(intern, &ctx, &data, &data_size);

	if (!php_wasm_memory_check_bounds(offset, sizeof(float), data_size)) {
		zend_throw_exception(wasm_ce_Exception, "Memory access out of bounds", 0);
		RETURN_THROWS();
	}

	float val;
	memcpy(&val, data + offset, sizeof(float));
	RETURN_DOUBLE((double)val);
}

PHP_METHOD(Wasm_Memory, writeF32)
{
	zend_long offset;
	double value;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(offset)
		Z_PARAM_DOUBLE(value)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_memory_t *intern = php_wasm_memory_from_obj(Z_OBJ_P(ZEND_THIS));
	WASM_CHECK_INITIALIZED(intern, store, "Wasm\\Memory");
	wasmtime_context_t *ctx;
	uint8_t *data;
	size_t data_size;
	php_wasm_memory_get_context(intern, &ctx, &data, &data_size);

	if (!php_wasm_memory_check_bounds(offset, sizeof(float), data_size)) {
		zend_throw_exception(wasm_ce_Exception, "Memory access out of bounds", 0);
		RETURN_THROWS();
	}

	float val = (float)value;
	memcpy(data + offset, &val, sizeof(float));
}

PHP_METHOD(Wasm_Memory, readF64)
{
	zend_long offset;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(offset)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_memory_t *intern = php_wasm_memory_from_obj(Z_OBJ_P(ZEND_THIS));
	WASM_CHECK_INITIALIZED(intern, store, "Wasm\\Memory");
	wasmtime_context_t *ctx;
	uint8_t *data;
	size_t data_size;
	php_wasm_memory_get_context(intern, &ctx, &data, &data_size);

	if (!php_wasm_memory_check_bounds(offset, sizeof(double), data_size)) {
		zend_throw_exception(wasm_ce_Exception, "Memory access out of bounds", 0);
		RETURN_THROWS();
	}

	double val;
	memcpy(&val, data + offset, sizeof(double));
	RETURN_DOUBLE(val);
}

PHP_METHOD(Wasm_Memory, writeF64)
{
	zend_long offset;
	double value;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(offset)
		Z_PARAM_DOUBLE(value)
	ZEND_PARSE_PARAMETERS_END();

	php_wasm_memory_t *intern = php_wasm_memory_from_obj(Z_OBJ_P(ZEND_THIS));
	WASM_CHECK_INITIALIZED(intern, store, "Wasm\\Memory");
	wasmtime_context_t *ctx;
	uint8_t *data;
	size_t data_size;
	php_wasm_memory_get_context(intern, &ctx, &data, &data_size);

	if (!php_wasm_memory_check_bounds(offset, sizeof(double), data_size)) {
		zend_throw_exception(wasm_ce_Exception, "Memory access out of bounds", 0);
		RETURN_THROWS();
	}

	memcpy(data + offset, &value, sizeof(double));
}

PHP_METHOD(Wasm_Memory, size)
{
	ZEND_PARSE_PARAMETERS_NONE();

	php_wasm_memory_t *intern = php_wasm_memory_from_obj(Z_OBJ_P(ZEND_THIS));
	WASM_CHECK_INITIALIZED(intern, store, "Wasm\\Memory");
	php_wasm_store_t *store_intern = Z_WASM_STORE_P(&intern->store);
	wasmtime_context_t *ctx = php_wasm_store_context(store_intern);

	RETURN_LONG((zend_long)wasmtime_memory_data_size(ctx, &intern->memory));
}

PHP_METHOD(Wasm_Memory, grow)
{
	zend_long delta;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(delta)
	ZEND_PARSE_PARAMETERS_END();

	if (delta < 0) {
		zend_throw_exception(wasm_ce_Exception, "Delta pages must not be negative", 0);
		RETURN_THROWS();
	}

	php_wasm_memory_t *intern = php_wasm_memory_from_obj(Z_OBJ_P(ZEND_THIS));
	WASM_CHECK_INITIALIZED(intern, store, "Wasm\\Memory");
	php_wasm_store_t *store_intern = Z_WASM_STORE_P(&intern->store);
	wasmtime_context_t *ctx = php_wasm_store_context(store_intern);

	uint64_t prev_size;
	wasmtime_error_t *error = wasmtime_memory_grow(ctx, &intern->memory, (uint64_t)delta, &prev_size);

	if (error) {
		wasm_message_t msg;
		wasmtime_error_message(error, &msg);
		zend_throw_exception_ex(wasm_ce_Exception, 0, "%.*s", (int)msg.size, msg.data);
		wasm_byte_vec_delete(&msg);
		wasmtime_error_delete(error);
		RETURN_THROWS();
	}

	RETURN_LONG((zend_long)prev_size);
}

/* ---- Methods table ---- */

const zend_function_entry wasm_memory_methods[] = {
	PHP_ME(Wasm_Memory, read, arginfo_class_Wasm_Memory_read, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_Memory, write, arginfo_class_Wasm_Memory_write, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_Memory, readI32, arginfo_class_Wasm_Memory_readI32, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_Memory, writeI32, arginfo_class_Wasm_Memory_writeI32, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_Memory, readI64, arginfo_class_Wasm_Memory_readI64, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_Memory, writeI64, arginfo_class_Wasm_Memory_writeI64, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_Memory, readF32, arginfo_class_Wasm_Memory_readF32, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_Memory, writeF32, arginfo_class_Wasm_Memory_writeF32, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_Memory, readF64, arginfo_class_Wasm_Memory_readF64, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_Memory, writeF64, arginfo_class_Wasm_Memory_writeF64, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_Memory, size, arginfo_class_Wasm_Memory_size, ZEND_ACC_PUBLIC)
	PHP_ME(Wasm_Memory, grow, arginfo_class_Wasm_Memory_grow, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
