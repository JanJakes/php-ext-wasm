#ifndef PHP_WASM_H
#define PHP_WASM_H

#include "php.h"

#define PHP_WASM_EXTNAME "wasm"
#define PHP_WASM_VERSION "0.1.0"

extern zend_module_entry wasm_module_entry;
#define phpext_wasm_ptr &wasm_module_entry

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

#endif /* PHP_WASM_H */
