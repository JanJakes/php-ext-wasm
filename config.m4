dnl config.m4 for the wasm extension

PHP_ARG_WITH([wasm],
  [for WebAssembly support via Wasmtime],
  [AS_HELP_STRING([--with-wasm@<:@=DIR@:>@],
    [Include WebAssembly support. DIR is the path to the Wasmtime C API directory.])])

if test "$PHP_WASM" != "no"; then
  dnl Search for wasmtime headers and library
  SEARCH_DIRS="$PHP_WASM $abs_srcdir/wasmtime-c-api ./wasmtime-c-api /opt/homebrew /usr/local"

  WASMTIME_DIR=""
  for dir in $SEARCH_DIRS; do
    if test -f "$dir/include/wasmtime.h"; then
      WASMTIME_DIR="$dir"
      break
    fi
  done

  if test -z "$WASMTIME_DIR"; then
    AC_MSG_ERROR([wasmtime.h not found. Install the Wasmtime C API or specify its path with --with-wasm=DIR.])
  fi

  dnl Check for the dynamic library
  if test ! -f "$WASMTIME_DIR/lib/libwasmtime.dylib" && test ! -f "$WASMTIME_DIR/lib/libwasmtime.so"; then
    AC_MSG_ERROR([libwasmtime shared library not found in $WASMTIME_DIR/lib])
  fi

  PHP_ADD_INCLUDE([$WASMTIME_DIR/include])
  PHP_ADD_LIBRARY_WITH_PATH([wasmtime], [$WASMTIME_DIR/lib], [WASM_SHARED_LIBADD])

  PHP_SUBST([WASM_SHARED_LIBADD])
  PHP_NEW_EXTENSION([wasm], [php_wasm.c wasm_enums.c wasm_exceptions.c wasm_types.c wasm_config.c wasm_wasi_config.c wasm_engine.c wasm_module.c wasm_store.c wasm_linker.c wasm_caller.c wasm_instance.c wasm_func.c wasm_memory.c wasm_global.c wasm_table.c], [$ext_shared],, [-std=c11 -Wall -Wextra -Werror -Wno-unused-parameter])
fi
