#include "php_wasm.h"
#include <Zend/zend_exceptions.h>

bool php_wasm_val_to_zval(const wasmtime_val_t *val, zval *result, zval *store_zv)
{
	switch (val->kind) {
		case WASMTIME_I32:
			ZVAL_LONG(result, val->of.i32);
			return true;
		case WASMTIME_I64:
			ZVAL_LONG(result, val->of.i64);
			return true;
		case WASMTIME_F32:
			ZVAL_DOUBLE(result, (double)val->of.f32);
			return true;
		case WASMTIME_F64:
			ZVAL_DOUBLE(result, val->of.f64);
			return true;
		case WASMTIME_FUNCREF: {
			wasmtime_func_t null_func;
			memset(&null_func, 0, sizeof(wasmtime_func_t));
			if (memcmp(&val->of.funcref, &null_func, sizeof(wasmtime_func_t)) == 0) {
				ZVAL_NULL(result);
				return true;
			}
			object_init_ex(result, wasm_ce_Func);
			php_wasm_func_t *func_intern = php_wasm_func_from_obj(Z_OBJ_P(result));
			func_intern->func = val->of.funcref;
			if (store_zv) {
				ZVAL_COPY(&func_intern->store, store_zv);
				php_wasm_store_t *store_intern = php_wasm_store_from_obj(Z_OBJ_P(store_zv));
				func_intern->functype = wasmtime_func_type(
					php_wasm_store_context(store_intern), &func_intern->func);
			}
			return true;
		}
		default:
			zend_throw_exception_ex(wasm_ce_Exception, 0,
				"Unsupported WASM value type: %d", val->kind);
			return false;
	}
}

bool php_wasm_zval_to_val(zval *zv, wasm_valkind_t expected, wasmtime_val_t *result)
{
	switch (expected) {
		case WASM_I32: {
			zend_long v = zval_get_long(zv);
			if (v < INT32_MIN || v > INT32_MAX) {
				zend_throw_exception_ex(zend_ce_value_error, 0,
					"Value " ZEND_LONG_FMT " is out of range for i32", v);
				return false;
			}
			result->kind = WASMTIME_I32;
			result->of.i32 = (int32_t)v;
			return true;
		}
		case WASM_I64:
			result->kind = WASMTIME_I64;
			result->of.i64 = (int64_t)zval_get_long(zv);
			return true;
		case WASM_F32:
			result->kind = WASMTIME_F32;
			result->of.f32 = (float)zval_get_double(zv);
			return true;
		case WASM_F64:
			result->kind = WASMTIME_F64;
			result->of.f64 = zval_get_double(zv);
			return true;
		case WASM_FUNCREF:
			result->kind = WASMTIME_FUNCREF;
			if (Z_TYPE_P(zv) == IS_NULL) {
				memset(&result->of.funcref, 0, sizeof(wasmtime_func_t));
				return true;
			}
			if (Z_TYPE_P(zv) != IS_OBJECT || !instanceof_function(Z_OBJCE_P(zv), wasm_ce_Func)) {
				zend_type_error("Expected Wasm\\Func or null for funcref parameter");
				return false;
			}
			result->of.funcref = php_wasm_func_from_obj(Z_OBJ_P(zv))->func;
			return true;
		case WASM_EXTERNREF:
			zend_throw_exception(wasm_ce_Exception,
				"externref is not yet supported", 0);
			return false;
		default:
			zend_throw_exception_ex(wasm_ce_Exception, 0,
				"Unsupported WASM value type: %d", expected);
			return false;
	}
}
