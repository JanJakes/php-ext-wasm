#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include "php_wasm.h"
#include "wasm_arginfo.h"
#include <ext/standard/info.h>
#include <wasmtime.h>

PHP_MINIT_FUNCTION(wasm)
{
	php_wasm_register_enums();
	php_wasm_register_exceptions();
	php_wasm_register_types();
	php_wasm_register_config();
	php_wasm_register_wasi_config();
	php_wasm_register_engine();
	php_wasm_register_module();
	php_wasm_register_store();
	php_wasm_register_linker();
	php_wasm_register_caller();
	php_wasm_register_instance();
	return SUCCESS;
}

PHP_MINFO_FUNCTION(wasm)
{
	php_info_print_table_start();
	php_info_print_table_header(2, "wasm support", "enabled");
	php_info_print_table_row(2, "Extension version", PHP_WASM_VERSION);
	php_info_print_table_row(2, "Wasmtime version", WASMTIME_VERSION);
	php_info_print_table_end();
}

zend_module_entry wasm_module_entry = {
	STANDARD_MODULE_HEADER,
	PHP_WASM_EXTNAME,
	ext_functions,
	PHP_MINIT(wasm),
	NULL, /* MSHUTDOWN */
	NULL, /* RINIT */
	NULL, /* RSHUTDOWN */
	PHP_MINFO(wasm),
	PHP_WASM_VERSION,
	STANDARD_MODULE_PROPERTIES
};

#ifdef COMPILE_DL_WASM
# ifdef ZTS
ZEND_TSRMLS_CACHE_DEFINE()
# endif
ZEND_GET_MODULE(wasm)
#endif
