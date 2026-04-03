#ifndef PHP_WASM_H
#define PHP_WASM_H

#include "php.h"

#define PHP_WASM_EXTNAME "wasm"
#define PHP_WASM_VERSION "0.1.0"

extern zend_module_entry wasm_module_entry;
#define phpext_wasm_ptr &wasm_module_entry

PHP_MINIT_FUNCTION(wasm);
PHP_MINFO_FUNCTION(wasm);

#endif /* PHP_WASM_H */
