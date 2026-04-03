# ext/wasm Implementation Plan

> **For Claude:** REQUIRED SUB-SKILL: Use superpowers:executing-plans to implement this plan task-by-task.

**Goal:** Build a PHP 8.4 C extension for embedding WebAssembly via Wasmtime's C API.

**Architecture:** Each Wasmtime concept maps to a PHP class in the `\Wasm` namespace. Classes wrap C structs with `zend_object` at the end. Ownership is tracked via PHP references (child objects hold a zval reference to their parent). All classes are `final` and `@not-serializable`. The stub file (`wasm.stub.php`) generates arginfo via `gen_stub.php`.

**Tech Stack:** C, PHP 8.4 internals (Zend API), Wasmtime C API, autoconf/make, phpt tests.

**Design doc:** `docs/plans/2026-04-03-php-ext-wasm-design.md`

---

## Prerequisites

Install the Wasmtime C API. Download the latest release from https://github.com/bytecodealliance/wasmtime/releases (the `*-c-api.tar.xz` artifact for your platform). Extract to a known location, e.g. `/usr/local`:

```bash
# Example for macOS ARM:
tar xf wasmtime-v*-aarch64-macos-c-api.tar.xz
sudo cp -r wasmtime-v*-c-api/lib/* /usr/local/lib/
sudo cp -r wasmtime-v*-c-api/include/* /usr/local/include/
```

Verify: `ls /usr/local/include/wasmtime.h` and `ls /usr/local/lib/libwasmtime.*`

PHP 8.4 development headers must be installed (`php-config --version` should show 8.4.x).

---

## Phase 1: Foundation

### Task 1: Extension Skeleton

Get a minimal extension compiling, loading, and showing in `phpinfo()`.

**Files:**
- Create: `config.m4`
- Create: `php_wasm.h`
- Create: `php_wasm.c`
- Create: `wasm.stub.php`
- Create: `tests/001-extension-loaded.phpt`

**Step 1: Create `config.m4`**

```m4
PHP_ARG_WITH([wasm],
  [for WebAssembly support],
  [AS_HELP_STRING([--with-wasm@<:@=DIR@:>@],
    [Include WebAssembly support via Wasmtime])])

if test "$PHP_WASM" != "no"; then
  if test "$PHP_WASM" != "yes" && test -n "$PHP_WASM"; then
    WASMTIME_DIR="$PHP_WASM"
  else
    SEARCH_PATH="/usr/local /usr /opt/homebrew"
    SEARCH_FOR="/include/wasmtime.h"
    for i in $SEARCH_PATH; do
      if test -r "$i/$SEARCH_FOR"; then
        WASMTIME_DIR=$i
        break
      fi
    done
  fi

  AC_MSG_CHECKING([for Wasmtime C API headers])
  if test -z "$WASMTIME_DIR"; then
    AC_MSG_RESULT([not found])
    AC_MSG_ERROR([Wasmtime C API not found. Install it or use --with-wasm=DIR])
  fi
  AC_MSG_RESULT([found in $WASMTIME_DIR])

  PHP_ADD_INCLUDE([$WASMTIME_DIR/include])

  PHP_CHECK_LIBRARY([wasmtime], [wasmtime_engine_new], [
    PHP_ADD_LIBRARY_WITH_PATH([wasmtime],
      [$WASMTIME_DIR/$PHP_LIBDIR],
      [WASM_SHARED_LIBADD])
    AC_DEFINE([HAVE_WASM], [1],
      [Define to 1 if the PHP extension 'wasm' is available.])
  ], [
    AC_MSG_FAILURE([Wasmtime library not found or unusable.])
  ], [-L$WASMTIME_DIR/$PHP_LIBDIR])

  PHP_NEW_EXTENSION([wasm],
    [php_wasm.c],
    [$ext_shared],,
    [-DZEND_ENABLE_STATIC_TSRMLS_CACHE=1 -std=c11 -Wall -Wextra -Werror])
  PHP_INSTALL_HEADERS([ext/wasm], [php_wasm.h])
  PHP_SUBST([WASM_SHARED_LIBADD])
fi
```

**Step 2: Create `php_wasm.h`**

```c
#ifndef PHP_WASM_H
#define PHP_WASM_H

extern zend_module_entry wasm_module_entry;
#define phpext_wasm_ptr &wasm_module_entry

#define PHP_WASM_VERSION "0.1.0"

#if defined(ZTS) && defined(COMPILE_DL_WASM)
ZEND_TSRMLS_CACHE_EXTERN()
#endif

#endif /* PHP_WASM_H */
```

**Step 3: Create `php_wasm.c`**

```c
#ifdef HAVE_CONFIG_H
# include <config.h>
#endif

#include "php.h"
#include "ext/standard/info.h"
#include "php_wasm.h"
#include "wasm_arginfo.h"

#include <wasmtime.h>

PHP_MINIT_FUNCTION(wasm)
{
    return SUCCESS;
}

PHP_MINFO_FUNCTION(wasm)
{
    php_info_print_table_start();
    php_info_print_table_row(2, "WebAssembly support", "enabled");
    php_info_print_table_row(2, "Wasmtime version", wasmtime_version());
    php_info_print_table_end();
}

zend_module_entry wasm_module_entry = {
    STANDARD_MODULE_HEADER,
    "wasm",
    ext_functions,
    PHP_MINIT(wasm),
    NULL,
    NULL,
    NULL,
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
```

**Step 4: Create `wasm.stub.php`** (minimal, just enough for gen_stub.php)

```php
<?php

/** @generate-class-entries static */
```

**Step 5: Generate arginfo**

```bash
php path/to/php-src/build/gen_stub.php wasm.stub.php
```

This creates `wasm_arginfo.h`. If gen_stub.php is not available, create a minimal one manually:

```c
/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: ... */

static const zend_function_entry ext_functions[] = {
	ZEND_FE_END
};
```

**Step 6: Build and test**

```bash
phpize
./configure --with-wasm
make -j$(nproc)
```

**Step 7: Write the test `tests/001-extension-loaded.phpt`**

```
--TEST--
ext/wasm loads successfully
--EXTENSIONS--
wasm
--FILE--
<?php
var_dump(extension_loaded('wasm'));
?>
--EXPECT--
bool(true)
```

**Step 8: Run the test**

```bash
make test TESTS=tests/001-extension-loaded.phpt
```

Expected: PASS.

**Step 9: Commit**

```
git add config.m4 php_wasm.h php_wasm.c wasm.stub.php wasm_arginfo.h tests/001-extension-loaded.phpt
git commit -m "Add extension skeleton with Wasmtime linking"
```

---

### Task 2: Enums

Register all five enums: `Wasm\ValType`, `Wasm\OptLevel`, `Wasm\TrapCode`, `Wasm\WasiDirPerms`, `Wasm\WasiFilePerms`.

**Files:**
- Modify: `wasm.stub.php` — add enum definitions
- Regenerate: `wasm_arginfo.h`
- Modify: `php_wasm.h` — declare `zend_class_entry*` pointers
- Create: `wasm_enums.c` — MINIT registration function
- Modify: `php_wasm.c` — include and call enum registration
- Modify: `config.m4` — add `wasm_enums.c` to source list
- Create: `tests/enums-valtype.phpt`
- Create: `tests/enums-trapcode.phpt`
- Create: `tests/enums-optlevel.phpt`
- Create: `tests/enums-wasi-perms.phpt`

**Step 1: Add enums to `wasm.stub.php`**

```php
namespace Wasm {
    enum ValType: int {
        case I32 = 0;
        case I64 = 1;
        case F32 = 2;
        case F64 = 3;
        case FuncRef = 4;
        case ExternRef = 5;
    }

    enum OptLevel: int {
        case None = 0;
        case Speed = 1;
        case SpeedAndSize = 2;
    }

    enum TrapCode: int {
        case StackOverflow = 0;
        case MemoryOutOfBounds = 1;
        case HeapMisaligned = 2;
        case TableOutOfBounds = 3;
        case IndirectCallToNull = 4;
        case BadSignature = 5;
        case IntegerOverflow = 6;
        case IntegerDivisionByZero = 7;
        case BadConversionToInteger = 8;
        case UnreachableCodeReached = 9;
        case Interrupt = 10;
        case AlwaysTrapAdapter = 11;
        case OutOfFuel = 12;
        case GuestPanic = 13;
    }

    enum WasiDirPerms: int {
        case Read = 1;
        case MutateDirectory = 2;
        case All = 3;
    }

    enum WasiFilePerms: int {
        case Read = 1;
        case Write = 2;
        case All = 3;
    }
}
```

**Step 2: Regenerate `wasm_arginfo.h`**

The generated file will contain `register_class_Wasm_ValType()` etc. functions.

**Step 3: Create `wasm_enums.c`**

Declare `zend_class_entry*` pointers for each enum. Create a `php_wasm_register_enums()` function that calls each generated `register_class_Wasm_*()`. Add the `zend_class_entry*` declarations as `extern` in `php_wasm.h`.

**Step 4: Wire into MINIT**

Call `php_wasm_register_enums()` from `PHP_MINIT_FUNCTION(wasm)`.

**Step 5: Add `wasm_enums.c` to `config.m4`**

Update the `PHP_NEW_EXTENSION` source list.

**Step 6: Write tests**

`tests/enums-valtype.phpt` — verify all cases exist, have correct values, and are backed by int:

```
--TEST--
Wasm\ValType enum
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\ValType;

var_dump(ValType::I32->value);
var_dump(ValType::I64->value);
var_dump(ValType::F32->value);
var_dump(ValType::F64->value);
var_dump(ValType::FuncRef->value);
var_dump(ValType::ExternRef->value);
var_dump(ValType::from(0) === ValType::I32);
?>
--EXPECT--
int(0)
int(1)
int(2)
int(3)
int(4)
int(5)
bool(true)
```

Similar tests for the other enums.

**Step 7: Build, test, commit**

```bash
make -j$(nproc) && make test TESTS=tests/enums-*.phpt
git add -A && git commit -m "Add Wasm enums (ValType, OptLevel, TrapCode, WasiDirPerms, WasiFilePerms)"
```

---

### Task 3: Exception Hierarchy

Register: `Wasm\Exception`, `Wasm\CompileException`, `Wasm\LinkException`, `Wasm\TrapException`, `Wasm\ResourceLimitException`.

`TrapException` has additional methods: `getTrapCode(): TrapCode` and `getWasmTrace(): array`. These require custom properties and methods.

**Files:**
- Modify: `wasm.stub.php` — add exception classes
- Regenerate: `wasm_arginfo.h`
- Modify: `php_wasm.h` — declare class entries
- Create: `wasm_exceptions.c` — registration + TrapException methods
- Modify: `php_wasm.c` — include and call registration
- Modify: `config.m4` — add source
- Create: `tests/exceptions-hierarchy.phpt`
- Create: `tests/exceptions-trap.phpt`

**Step 1: Add to `wasm.stub.php`**

```php
namespace Wasm {
    /** @strict-properties */
    class Exception extends \Exception {}

    /** @strict-properties */
    class CompileException extends Exception {}

    /** @strict-properties */
    class LinkException extends Exception {}

    /** @strict-properties */
    class TrapException extends Exception {
        public function getTrapCode(): TrapCode {}
        public function getWasmTrace(): array {}
    }

    /** @strict-properties */
    class ResourceLimitException extends TrapException {}
}
```

**Step 2: Implement `wasm_exceptions.c`**

- `TrapException` stores `TrapCode` and trace array as declared properties (set when thrown)
- `getTrapCode()` returns `$this->trapCode` (a stored TrapCode enum case)
- `getWasmTrace()` returns `$this->wasmTrace` (a stored array of FrameInfo objects)
- Create a helper function `php_wasm_throw_trap(wasm_trap_t *trap)` that:
  1. Extracts the trap message
  2. Extracts the trap code and maps to `Wasm\TrapCode` enum case
  3. Extracts stack frames and builds FrameInfo array (Task 4 adds FrameInfo)
  4. Creates and throws a `TrapException` (or `ResourceLimitException` for OutOfFuel/Interrupt)

For now, implement `getTrapCode()` and `getWasmTrace()` as property accessors. The helper function will be completed once FrameInfo exists.

**Step 3: Write tests, build, commit**

Test that the hierarchy is correct (`instanceof` checks), that `TrapException` can be caught as `Exception`, etc.

```
git commit -m "Add Wasm exception hierarchy"
```

---

### Task 4: Type Classes (FuncType, GlobalType, FrameInfo)

**Files:**
- Modify: `wasm.stub.php`
- Regenerate: `wasm_arginfo.h`
- Modify: `php_wasm.h`
- Create: `wasm_types.c`
- Modify: `php_wasm.c` + `config.m4`
- Create: `tests/types-functype.phpt`
- Create: `tests/types-globaltype.phpt`
- Create: `tests/types-frameinfo.phpt`

**Step 1: Add to `wasm.stub.php`**

```php
namespace Wasm {
    /** @not-serializable */
    final class FuncType {
        /** @param list<ValType> $params */
        /** @param list<ValType> $results */
        public function __construct(array $params, array $results) {}
        /** @return list<ValType> */
        public function getParams(): array {}
        /** @return list<ValType> */
        public function getResults(): array {}
    }

    /** @not-serializable */
    final class GlobalType {
        public function getValType(): ValType {}
        public function isMutable(): bool {}
    }

    /** @not-serializable */
    final class FrameInfo {
        public function getModuleName(): ?string {}
        public function getFuncName(): ?string {}
        public function getFuncIndex(): int {}
        public function getModuleOffset(): int {}
    }
}
```

**Step 2: Implement `wasm_types.c`**

**FuncType** wraps `wasm_functype_t*`:
- `__construct(array $params, array $results)` — validates each element is a `ValType` enum case, builds `wasm_functype_t` from `wasm_valtype_vec_t`
- `getParams()` / `getResults()` — reads from the stored `wasm_functype_t` and returns PHP arrays of `ValType` enum cases
- `free_obj` calls `wasm_functype_delete()`

**GlobalType** wraps `wasm_globaltype_t*`:
- Not user-constructable (no `__construct`). Created internally when reading globals.
- `getValType()` returns a `ValType` enum case
- `isMutable()` returns bool

**FrameInfo** stores values directly (no C pointer):
- Not user-constructable. Created internally by `TrapException`.
- Properties: `moduleName` (?string), `funcName` (?string), `funcIndex` (int), `moduleOffset` (int)
- Simple getters return the stored values

All three classes use the standard object handler pattern: custom struct with `zend_object` at end, `create_object`, `free_obj`, `from_obj` inline function.

**Step 3: Write tests**

Test FuncType construction and introspection:
```php
$ft = new Wasm\FuncType([Wasm\ValType::I32, Wasm\ValType::I32], [Wasm\ValType::I64]);
var_dump($ft->getParams()); // [ValType::I32, ValType::I32]
var_dump($ft->getResults()); // [ValType::I64]
```

Test FuncType with invalid input (non-ValType element) throws TypeError.

**Step 4: Build, test, commit**

```
git commit -m "Add FuncType, GlobalType, and FrameInfo classes"
```

---

## Phase 2: Core Engine

### Task 5: Config

**Files:**
- Modify: `wasm.stub.php`
- Regenerate: `wasm_arginfo.h`
- Modify: `php_wasm.h`
- Create: `wasm_config.c`
- Modify: `php_wasm.c` + `config.m4`
- Create: `tests/config-basic.phpt`
- Create: `tests/config-options.phpt`

**Step 1: Add to `wasm.stub.php`**

```php
namespace Wasm {
    /** @not-serializable */
    final class Config {
        public function __construct() {}
        public function setCraneliftOptLevel(OptLevel $level): void {}
        public function setConsumeFuel(bool $enable): void {}
        public function setEpochInterruption(bool $enable): void {}
        public function setWasmSIMD(bool $enable): void {}
        public function setWasmThreads(bool $enable): void {}
        public function setWasmMemory64(bool $enable): void {}
    }
}
```

**Step 2: Implement `wasm_config.c`**

Wraps `wasm_config_t*`:
- `__construct()` calls `wasm_config_new()`
- Each setter calls the corresponding `wasmtime_config_*()` function
- `free_obj` calls `wasm_config_delete()` if the config hasn't been consumed by an Engine
- Track a `bool consumed` flag. Once passed to Engine, set it to true and NULL the pointer (Engine takes ownership). Subsequent setter calls should throw.

**Step 3: Write tests, build, commit**

Test construction, setting options, and that using a consumed Config throws.

```
git commit -m "Add Wasm\Config class"
```

---

### Task 6: Engine

**Files:**
- Modify: `wasm.stub.php` + regenerate arginfo
- Modify: `php_wasm.h`
- Create: `wasm_engine.c`
- Modify: `php_wasm.c` + `config.m4`
- Create: `tests/engine-basic.phpt`
- Create: `tests/engine-with-config.phpt`

**Step 1: Add to stub**

```php
namespace Wasm {
    /** @not-serializable */
    final class Engine {
        public function __construct(?Config $config = null) {}
        public function incrementEpoch(): void {}
    }
}
```

**Step 2: Implement `wasm_engine.c`**

Wraps `wasm_engine_t*`:
- `__construct(?Config $config = null)`:
  - If config is null: `wasm_engine_new()`
  - If config given: `wasm_engine_new_with_config(config_ptr)` — takes ownership of the `wasm_config_t`, mark Config as consumed
- `incrementEpoch()` calls `wasm_engine_increment_epoch(engine)`
- `free_obj` calls `wasm_engine_delete()`

**Step 3: Write tests, build, commit**

```
git commit -m "Add Wasm\Engine class"
```

---

### Task 7: Module

**Files:**
- Modify: `wasm.stub.php` + regenerate arginfo
- Modify: `php_wasm.h`
- Create: `wasm_module.c`
- Modify: `php_wasm.c` + `config.m4`
- Create: `tests/module-from-wasm.phpt`
- Create: `tests/module-from-wat.phpt`
- Create: `tests/module-from-file.phpt`
- Create: `tests/module-compile-error.phpt`
- Create: `tests/module-imports-exports.phpt`

**Step 1: Add to stub**

```php
namespace Wasm {
    /** @not-serializable */
    final class Module {
        public function __construct(Engine $engine, string $wasm) {}
        public static function fromFile(Engine $engine, string $path): self {}
        public static function fromWat(Engine $engine, string $wat): self {}
        public function serialize(): string {}
        public function serializeToFile(string $path): void {}
        public static function deserialize(Engine $engine, string $bytes): self {}
        public static function deserializeFromFile(Engine $engine, string $path): self {}
        public function exports(): array {}
        public function imports(): array {}
    }
}
```

**Step 2: Implement `wasm_module.c`**

Wraps `wasmtime_module_t*` and holds a `zval` reference to the Engine:
- `__construct(Engine $engine, string $wasm)` — `wasmtime_module_new(engine, bytes, len, &module)`. On error, throw `CompileException`.
- `fromFile()` — read file with `php_stream_open_wrapper`, then compile. Throw on file error or compile error.
- `fromWat()` — `wasmtime_wat2wasm(wat, len, &wasm_bytes)`, then compile. Clean up intermediate bytes.
- `exports()` — `wasmtime_module_exports(module, &export_types)`, build associative array
- `imports()` — `wasmtime_module_imports(module, &import_types)`, build nested associative array
- `free_obj` — `wasmtime_module_delete(module)`, release Engine zval reference

Serialization methods are implemented here but tested separately in Task 19.

**Step 3: Write tests**

Test WAT compilation:
```php
$engine = new Wasm\Engine();
$module = Wasm\Module::fromWat($engine, '(module (func (export "add") (param i32 i32) (result i32) local.get 0 local.get 1 i32.add))');
var_dump($module instanceof Wasm\Module); // true
```

Test compile error:
```php
try {
    new Wasm\Module(new Wasm\Engine(), "invalid wasm bytes");
} catch (Wasm\CompileException $e) {
    echo "caught\n";
}
```

Test imports/exports introspection.

**Step 4: Build, test, commit**

```
git commit -m "Add Wasm\Module class"
```

---

### Task 8: Store

**Files:**
- Modify: `wasm.stub.php` + regenerate arginfo
- Modify: `php_wasm.h`
- Create: `wasm_store.c`
- Modify: `php_wasm.c` + `config.m4`
- Create: `tests/store-basic.phpt`

**Step 1: Add to stub**

```php
namespace Wasm {
    /** @not-serializable */
    final class Store {
        public function __construct(Engine $engine) {}
        public function setFuel(int $fuel): void {}
        public function getFuel(): int {}
        public function setEpochDeadline(int $ticksBeyondCurrent): void {}
        public function setLimits(
            ?int $memory = null,
            ?int $tableElements = null,
            ?int $instances = null,
            ?int $tables = null,
            ?int $memories = null,
        ): void {}
        public function setWasi(WasiConfig $wasi): void {}
    }
}
```

**Step 2: Implement `wasm_store.c`**

Wraps `wasmtime_store_t*` and holds a `zval` reference to the Engine:
- `__construct(Engine $engine)` — `wasmtime_store_new(engine, NULL, 0)`. Store the data parameter as NULL for now.
- `setFuel()` / `getFuel()` — `wasmtime_context_set_fuel()` / `wasmtime_context_get_fuel()`. These require fuel to be enabled in Config. If not enabled, Wasmtime returns an error — throw `Wasm\Exception`.
- `setEpochDeadline()` — `wasmtime_context_set_epoch_deadline()`
- `setLimits()` — `wasmtime_store_limiter()`. Pass -1 for null parameters (meaning unlimited).
- `setWasi()` — implemented in Task 18 (WASI integration). Stub it to throw "WASI not configured" for now, or implement it here with `wasmtime_context_set_wasi()`.
- `free_obj` — `wasmtime_store_delete()`, release Engine reference

Expose a helper `php_wasm_store_context(php_wasm_store_t *intern)` that returns `wasmtime_store_context(intern->store)`. This is used by all child objects.

**Step 3: Write tests, build, commit**

Test basic creation. Fuel tests will be more meaningful once we can execute modules (Task 20), but test that setFuel/getFuel round-trips when fuel is enabled.

```
git commit -m "Add Wasm\Store class"
```

---

## Phase 3: Instantiation

### Task 9: Linker

**Files:**
- Modify: `wasm.stub.php` + regenerate arginfo
- Modify: `php_wasm.h`
- Create: `wasm_linker.c`
- Modify: `php_wasm.c` + `config.m4`
- Create: `tests/linker-basic.phpt`

**Step 1: Add to stub**

```php
namespace Wasm {
    /** @not-serializable */
    final class Linker {
        public function __construct(Engine $engine) {}
        public function defineFunc(
            string $module,
            string $name,
            FuncType $type,
            \Closure $callback,
        ): void {}
        public function defineWasi(): void {}
        public function instantiate(Store $store, Module $module): Instance {}
    }
}
```

**Step 2: Implement `wasm_linker.c`**

Wraps `wasmtime_linker_t*` and holds a `zval` reference to the Engine:
- `__construct(Engine $engine)` — `wasmtime_linker_new(engine)`
- `defineFunc()` — implemented fully in Task 15 (Host Functions). Stub it for now.
- `defineWasi()` — `wasmtime_linker_define_wasi(linker)`. On error, throw `Wasm\Exception`.
- `instantiate(Store $store, Module $module)` — `wasmtime_linker_instantiate(linker, context, module, &instance, &trap)`. On error throw `LinkException`. On trap, throw `TrapException`. On success, create and return a `Wasm\Instance` object.
- `free_obj` — `wasmtime_linker_delete()`, release Engine reference

The `instantiate` method must verify that the Store and Module belong to the same Engine as the Linker. Compare the `wasm_engine_t*` pointers.

**Step 3: Write tests**

Test instantiating a simple module (no imports):
```php
$engine = new Wasm\Engine();
$module = Wasm\Module::fromWat($engine, '(module (func (export "f") (result i32) i32.const 42))');
$store = new Wasm\Store($engine);
$linker = new Wasm\Linker($engine);
$instance = $linker->instantiate($store, $module);
var_dump($instance instanceof Wasm\Instance); // true
```

**Step 4: Build, test, commit**

```
git commit -m "Add Wasm\Linker class"
```

---

### Task 10: Instance

**Files:**
- Modify: `wasm.stub.php` + regenerate arginfo
- Modify: `php_wasm.h`
- Create: `wasm_instance.c`
- Modify: `php_wasm.c` + `config.m4`
- Create: `tests/instance-exports.phpt`

**Step 1: Add to stub**

```php
namespace Wasm {
    /** @not-serializable */
    final class Instance {
        public function getFunc(string $name): ?Func {}
        public function getMemory(string $name): ?Memory {}
        public function getTable(string $name): ?Table {}
        public function getGlobal(string $name): ?Global_ {}
    }
}
```

**Step 2: Implement `wasm_instance.c`**

Stores `wasmtime_instance_t` (value type, 64-bit ID) and holds a `zval` reference to the Store:
- No `__construct` (not user-constructable — created by `Linker::instantiate()`)
- `getFunc(string $name)` — `wasmtime_instance_export_get(context, &instance, name, len, &item)`. If found and `item.kind == WASMTIME_EXTERN_FUNC`, create and return `Wasm\Func`. Otherwise null.
- `getMemory()`, `getTable()`, `getGlobal()` — same pattern with corresponding extern kinds
- `free_obj` — release Store reference (the instance ID is just a number, nothing to free)

Each `get*` method creates a new PHP object wrapping the export. The object holds a reference to the Store (keeping it alive).

**Step 3: Write tests**

Test getting exports from a module with a function and memory:
```php
$engine = new Wasm\Engine();
$module = Wasm\Module::fromWat($engine, '(module
    (memory (export "memory") 1)
    (func (export "get") (result i32) i32.const 42)
)');
$store = new Wasm\Store($engine);
$linker = new Wasm\Linker($engine);
$instance = $linker->instantiate($store, $module);

var_dump($instance->getFunc("get") instanceof Wasm\Func);       // true
var_dump($instance->getMemory("memory") instanceof Wasm\Memory); // true
var_dump($instance->getFunc("nonexistent"));                     // NULL
```

**Step 4: Build, test, commit**

```
git commit -m "Add Wasm\Instance class"
```

---

## Phase 4: Exports

### Task 11: Func

The most performance-critical class. `call()` does automatic PHP ↔ WASM value conversion.

**Files:**
- Modify: `wasm.stub.php` + regenerate arginfo
- Modify: `php_wasm.h`
- Create: `wasm_func.c`
- Modify: `php_wasm.c` + `config.m4`
- Create: `tests/func-call-i32.phpt`
- Create: `tests/func-call-i64.phpt`
- Create: `tests/func-call-f32.phpt`
- Create: `tests/func-call-f64.phpt`
- Create: `tests/func-call-void.phpt`
- Create: `tests/func-call-multi-return.phpt`
- Create: `tests/func-call-wrong-args.phpt`
- Create: `tests/func-gettype.phpt`

**Step 1: Add to stub**

```php
namespace Wasm {
    /** @not-serializable */
    final class Func {
        public function call(mixed ...$args): mixed {}
        public function getType(): FuncType {}
    }
}
```

**Step 2: Implement `wasm_func.c`**

Stores `wasmtime_func_t` (value type) and holds a `zval` reference to the Store. **Caches** `wasm_functype_t*` at creation time.

- Not user-constructable.

- `call(mixed ...$args)`:
  1. Check argument count against cached functype param count. Throw `ArgumentCountError` on mismatch.
  2. Stack-allocate `wasmtime_val_t args_raw[nparams]` (use VLA for small counts, heap for large).
  3. For each arg, convert PHP zval to `wasmtime_val_t` based on the expected `wasm_valtype_t`:
     - `WASM_I32`: `zval_get_long()`, check range, set `.kind = WASMTIME_I32, .of.i32 = val`
     - `WASM_I64`: `zval_get_long()`, set `.kind = WASMTIME_I64, .of.i64 = val`
     - `WASM_F32`: `zval_get_double()`, set `.kind = WASMTIME_F32, .of.f32 = (float)val`
     - `WASM_F64`: `zval_get_double()`, set `.kind = WASMTIME_F64, .of.f64 = val`
     - `WASM_FUNCREF`: expect `Wasm\Func` object, extract `wasmtime_func_t`
     - `WASM_EXTERNREF`: wrap zval as externref (requires externref support)
     - Type mismatch: throw `TypeError` with descriptive message
  4. Stack-allocate `wasmtime_val_t results_raw[nresults]`.
  5. Call `wasmtime_func_call(context, &func, args_raw, nparams, results_raw, nresults, &trap)`.
  6. If trap: call `php_wasm_throw_trap(trap)` and `RETURN_THROWS()`.
  7. If error: throw `Wasm\Exception`.
  8. Convert results back to PHP:
     - 0 results: return null
     - 1 result: return the converted value directly
     - N results: return an array of converted values
  9. Clean up any heap allocations.

- `getType()`:
  Create and return a `Wasm\FuncType` PHP object from the cached `wasm_functype_t*`.

**Step 3: Write tests**

Test calling a function that adds two i32s:
```php
$engine = new Wasm\Engine();
$module = Wasm\Module::fromWat($engine,
    '(module (func (export "add") (param i32 i32) (result i32) local.get 0 local.get 1 i32.add))'
);
$store = new Wasm\Store($engine);
$linker = new Wasm\Linker($engine);
$instance = $linker->instantiate($store, $module);
$add = $instance->getFunc("add");
var_dump($add->call(1, 2)); // int(3)
var_dump($add->call(-1, 1)); // int(0)
var_dump($add->call(2147483647, 1)); // int(-2147483648) — i32 overflow wraps
```

Test wrong arg count, wrong types, void return, multi-return, f64 precision.

**Step 4: Build, test, commit**

```
git commit -m "Add Wasm\Func class with automatic value conversion"
```

---

### Task 12: Memory

**Files:**
- Modify: `wasm.stub.php` + regenerate arginfo
- Modify: `php_wasm.h`
- Create: `wasm_memory.c`
- Modify: `php_wasm.c` + `config.m4`
- Create: `tests/memory-read-write.phpt`
- Create: `tests/memory-typed-accessors.phpt`
- Create: `tests/memory-bounds.phpt`
- Create: `tests/memory-grow.phpt`

**Step 1: Add to stub**

```php
namespace Wasm {
    /** @not-serializable */
    final class Memory {
        public function read(int $offset, int $length): string {}
        public function write(int $offset, string $data): void {}
        public function readI32(int $offset): int {}
        public function writeI32(int $offset, int $value): void {}
        public function readI64(int $offset): int {}
        public function writeI64(int $offset, int $value): void {}
        public function readF32(int $offset): float {}
        public function writeF32(int $offset, float $value): void {}
        public function readF64(int $offset): float {}
        public function writeF64(int $offset, float $value): void {}
        public function size(): int {}
        public function grow(int $deltaPages): int {}
    }
}
```

**Step 2: Implement `wasm_memory.c`**

Stores `wasmtime_memory_t` and holds a `zval` reference to the Store.

- `read(int $offset, int $length)`:
  1. Get data pointer: `wasmtime_memory_data(context, &memory)`
  2. Get data size: `wasmtime_memory_data_size(context, &memory)`
  3. Bounds check: `offset + length <= data_size` and `offset >= 0` and `length >= 0`. Throw `Wasm\Exception` on out of bounds.
  4. `RETURN_STRINGL(data + offset, length)` — this copies the bytes into a PHP string.

- `write(int $offset, string $data)`:
  1. Get data pointer and size
  2. Bounds check: `offset + ZSTR_LEN(data) <= data_size`
  3. `memcpy(data_ptr + offset, ZSTR_VAL(data), ZSTR_LEN(data))`

- Typed accessors (e.g. `readI32`):
  1. Bounds check: `offset + sizeof(int32_t) <= data_size`
  2. `memcpy(&val, data_ptr + offset, sizeof(int32_t))` — handles alignment safely
  3. WASM is little-endian. On big-endian hosts, byte-swap. On little-endian (x86, ARM LE), no-op.
  4. `RETURN_LONG(val)`

- `size()` — `RETURN_LONG(wasmtime_memory_data_size(context, &memory))`
- `grow(int $deltaPages)` — `wasmtime_memory_grow(context, &memory, delta, &prev_size)`. Return prev_size. On error throw `Wasm\Exception`.

**Step 3: Write tests**

```php
// Write and read back
$mem = $instance->getMemory("memory");
$mem->write(0, "hello");
var_dump($mem->read(0, 5)); // string(5) "hello"

// Typed accessors
$mem->writeI32(0, 42);
var_dump($mem->readI32(0)); // int(42)

// Bounds checking
try { $mem->read(-1, 1); } catch (Wasm\Exception $e) { echo "caught\n"; }
```

**Step 4: Build, test, commit**

```
git commit -m "Add Wasm\Memory class with typed accessors"
```

---

### Task 13: Global_

**Files:**
- Modify: `wasm.stub.php` + regenerate arginfo
- Modify: `php_wasm.h`
- Create: `wasm_global.c`
- Modify: `php_wasm.c` + `config.m4`
- Create: `tests/global-get-set.phpt`

**Step 1: Add to stub**

```php
namespace Wasm {
    /** @not-serializable */
    final class Global_ {
        public function get(): mixed {}
        public function set(mixed $value): void {}
        public function getType(): GlobalType {}
    }
}
```

**Step 2: Implement `wasm_global.c`**

Stores `wasmtime_global_t` and holds a `zval` reference to the Store.

- `get()` — `wasmtime_global_get(context, &global, &val)`, convert `wasmtime_val_t` to PHP value (same conversion as Func results)
- `set(mixed $value)` — convert PHP value to `wasmtime_val_t` based on global's type, `wasmtime_global_set(context, &global, &val)`. Throw on immutable globals.
- `getType()` — `wasmtime_global_type(context, &global)`, create `Wasm\GlobalType` object

**Step 3: Write tests using a WAT module with mutable and immutable globals**

```
git commit -m "Add Wasm\Global_ class"
```

---

### Task 14: Table

**Files:**
- Modify: `wasm.stub.php` + regenerate arginfo
- Modify: `php_wasm.h`
- Create: `wasm_table.c`
- Modify: `php_wasm.c` + `config.m4`
- Create: `tests/table-basic.phpt`

**Step 1: Add to stub**

```php
namespace Wasm {
    /** @not-serializable */
    final class Table {
        public function get(int $index): mixed {}
        public function set(int $index, mixed $value): void {}
        public function size(): int {}
        public function grow(int $delta, mixed $init): int {}
    }
}
```

**Step 2: Implement `wasm_table.c`**

Stores `wasmtime_table_t` and holds a `zval` reference to the Store.

- `get(int $index)` — `wasmtime_table_get(context, &table, index, &val)`. Convert funcref to `Wasm\Func`, externref to PHP value, null ref to null.
- `set(int $index, mixed $value)` — convert value to `wasmtime_val_t`, `wasmtime_table_set()`
- `size()` — `wasmtime_table_size(context, &table)`
- `grow(int $delta, mixed $init)` — `wasmtime_table_grow()`, return previous size

**Step 3: Write tests, build, commit**

```
git commit -m "Add Wasm\Table class"
```

---

## Phase 5: Host Integration

### Task 15: Host Functions (Linker::defineFunc)

**Files:**
- Modify: `wasm_linker.c` — implement `defineFunc()`
- Modify: `php_wasm.h` — host callback types
- Create: `tests/host-func-basic.phpt`
- Create: `tests/host-func-with-caller.phpt`
- Create: `tests/host-func-types.phpt`

**Step 1: Design the callback mechanism**

When `defineFunc()` is called:
1. Allocate a `php_wasm_host_func_env_t` struct on the heap containing:
   - `zval closure` — the PHP Closure (with refcount incremented)
   - `wasm_functype_t *functype` — a copy of the FuncType (for result type validation)
   - `bool has_caller` — whether the closure expects a Caller as first param (detect by reflection: check if first param type is `Wasm\Caller`)
2. Register via `wasmtime_linker_define_func(linker, module, mod_len, name, name_len, functype, php_wasm_host_callback, env, php_wasm_host_func_env_finalizer)`

The C callback `php_wasm_host_callback`:
```c
wasm_trap_t *php_wasm_host_callback(
    void *env,
    wasmtime_caller_t *caller,
    const wasmtime_val_t *args, size_t nargs,
    wasmtime_val_t *results, size_t nresults)
```
1. Cast `env` to `php_wasm_host_func_env_t*`
2. Convert `wasmtime_val_t` args to PHP zvals
3. If `has_caller`, create a temporary `Wasm\Caller` object wrapping the `wasmtime_caller_t*` and prepend it to the args
4. Call the closure via `call_user_function(NULL, NULL, &env->closure, &retval, argc, argv)`
5. If PHP exception was thrown during the callback, create a `wasm_trap_t` with the exception message and return it
6. Convert retval to `wasmtime_val_t` results
7. Invalidate the Caller object (set its internal pointer to NULL)
8. Return NULL (no trap)

The finalizer `php_wasm_host_func_env_finalizer` decrements the closure refcount and frees the struct.

**Step 2: Implement in `wasm_linker.c`**

**Step 3: Write tests**

Basic host function:
```php
$linker->defineFunc('env', 'add_ten',
    new Wasm\FuncType([Wasm\ValType::I32], [Wasm\ValType::I32]),
    function (int $x): int { return $x + 10; }
);
```

Host function with Caller:
```php
$linker->defineFunc('env', 'log',
    new Wasm\FuncType([Wasm\ValType::I32, Wasm\ValType::I32], []),
    function (Wasm\Caller $caller, int $ptr, int $len): void {
        $mem = $caller->getExport('memory');
        echo $mem->read($ptr, $len);
    }
);
```

Test that PHP exceptions in host functions become traps.

**Step 4: Build, test, commit**

```
git commit -m "Add host function support via Linker::defineFunc"
```

---

### Task 16: Caller

**Files:**
- Modify: `wasm.stub.php` + regenerate arginfo
- Modify: `php_wasm.h`
- Create: `wasm_caller.c`
- Modify: `php_wasm.c` + `config.m4`
- (Tests are in Task 15 — host-func-with-caller.phpt)

**Step 1: Add to stub**

```php
namespace Wasm {
    /** @not-serializable */
    final class Caller {
        public function getExport(string $name): Func|Memory|Table|Global_|null {}
    }
}
```

**Step 2: Implement `wasm_caller.c`**

Stores `wasmtime_caller_t*` (NOT owned — it's a temporary pointer valid only during the callback).

- Not user-constructable.
- `getExport(string $name)` — `wasmtime_caller_export_get(caller, name, len, &item)`. Create and return the appropriate export object. The export objects need a Store reference — get it from `wasmtime_caller_context()`.
- Mark the Caller as invalid after the host callback returns. Any subsequent `getExport()` call on an invalidated Caller throws `Wasm\Exception`.

The tricky part: export objects created from a Caller need a reference to the Store to stay alive. The Caller itself doesn't own the Store, but the host callback's env could hold a reference. Consider storing a `zval` reference to the Store in the host func env struct, or deriving it from the caller context.

Simplest approach: the host func env struct (from Task 15) stores a `zval` pointing to the Store. When creating export objects from Caller, use that Store reference.

**Step 3: Build, test, commit**

```
git commit -m "Add Wasm\Caller class"
```

---

## Phase 6: WASI

### Task 17: WasiConfig

**Files:**
- Modify: `wasm.stub.php` + regenerate arginfo
- Modify: `php_wasm.h`
- Create: `wasm_wasi_config.c`
- Modify: `php_wasm.c` + `config.m4`
- Create: `tests/wasi-config.phpt`

**Step 1: Add to stub**

```php
namespace Wasm {
    /** @not-serializable */
    final class WasiConfig {
        public function __construct() {}
        public function setArgv(array $args): void {}
        public function setEnv(array $env): void {}
        public function setStdinBytes(string $data): void {}
        public function inheritStdin(): void {}
        public function inheritStdout(): void {}
        public function inheritStderr(): void {}
        public function setStdoutFile(string $path): void {}
        public function setStderrFile(string $path): void {}
        public function preopenDir(
            string $hostPath,
            string $guestPath,
            WasiDirPerms $dirPerms = WasiDirPerms::Read,
            WasiFilePerms $filePerms = WasiFilePerms::Read,
        ): void {}
    }
}
```

**Step 2: Implement `wasm_wasi_config.c`**

Wraps `wasi_config_t*`:
- `__construct()` — `wasi_config_new()`
- Each method calls the corresponding `wasi_config_*()` C API function
- `setEnv()` — iterate the PHP associative array, build parallel `names[]` and `values[]` char arrays, call `wasi_config_set_env(config, count, names, values)`
- `setArgv()` — iterate the PHP array, build `argv[]` char array, call `wasi_config_set_argv(config, argc, argv)`
- `preopenDir()` — extract enum values for dir/file perms, call `wasi_config_preopen_dir(config, host, guest, dir_perms, file_perms)`
- Track `bool consumed` flag (same pattern as Config)
- `free_obj` — `wasi_config_delete()` if not consumed

**Step 3: Write tests, build, commit**

```
git commit -m "Add Wasm\WasiConfig class"
```

---

### Task 18: WASI Integration

Wire up `Store::setWasi()` and test end-to-end WASI execution.

**Files:**
- Modify: `wasm_store.c` — implement `setWasi()`
- Create: `tests/wasi-hello-world.phpt`
- Create: `tests/wasi-argv.phpt`
- Create: `tests/wasi-env.phpt`
- Create: `tests/wasi-filesystem.phpt`

**Step 1: Implement `Store::setWasi()`**

In `wasm_store.c`:
- Get the `wasi_config_t*` from the WasiConfig object
- Mark the WasiConfig as consumed
- Call `wasmtime_context_set_wasi(context, wasi_config)`
- On error, throw `Wasm\Exception`

**Step 2: Write WASI hello world test**

Compile a minimal WASI program that writes to stdout. Test that it works end-to-end:

```php
$engine = new Wasm\Engine();
// A WAT module that calls fd_write to print "hello"
$wat = '(module
    (import "wasi_snapshot_preview1" "fd_write"
        (func $fd_write (param i32 i32 i32 i32) (result i32)))
    (memory (export "memory") 1)
    (data (i32.const 8) "hello\n")
    (func (export "_start")
        ;; iov_base = 8, iov_len = 6
        (i32.store (i32.const 0) (i32.const 8))
        (i32.store (i32.const 4) (i32.const 6))
        ;; fd_write(stdout=1, iovs=0, iovs_len=1, nwritten=14)
        (call $fd_write (i32.const 1) (i32.const 0) (i32.const 1) (i32.const 14))
        drop
    )
)';
$module = Wasm\Module::fromWat($engine, $wat);
$store = new Wasm\Store($engine);
$wasi = new Wasm\WasiConfig();
$wasi->inheritStdout();
$store->setWasi($wasi);
$linker = new Wasm\Linker($engine);
$linker->defineWasi();
$instance = $linker->instantiate($store, $module);
$instance->getFunc("_start")->call();
// Expected output: "hello\n"
```

**Step 3: Test argv, env, and filesystem preopens**

**Step 4: Build, test, commit**

```
git commit -m "Add WASI integration (Store::setWasi, end-to-end tests)"
```

---

## Phase 7: Advanced Features

### Task 19: Module Serialization

**Files:**
- Create: `tests/module-serialize.phpt`
- Create: `tests/module-serialize-file.phpt`
- Create: `tests/module-deserialize-invalid.phpt`

The methods are already in `wasm_module.c` from Task 7. This task writes tests and fixes any issues.

**Step 1: Implement serialize/deserialize in `wasm_module.c`** (if stubbed in Task 7)

- `serialize()` — `wasmtime_module_serialize(module, &bytes)`. Return as PHP string.
- `serializeToFile(string $path)` — serialize, then write to file via `php_stream_open_wrapper`.
- `deserialize(Engine $engine, string $bytes)` — `wasmtime_module_deserialize(engine, bytes, len, &module)`. On error throw `CompileException`.
- `deserializeFromFile(Engine $engine, string $path)` — `wasmtime_module_deserialize_file(engine, path, &module)`.

**Step 2: Write tests**

Round-trip test:
```php
$engine = new Wasm\Engine();
$module = Wasm\Module::fromWat($engine, '(module (func (export "f") (result i32) i32.const 42))');
$bytes = $module->serialize();
$module2 = Wasm\Module::deserialize($engine, $bytes);
$store = new Wasm\Store($engine);
$linker = new Wasm\Linker($engine);
$instance = $linker->instantiate($store, $module2);
var_dump($instance->getFunc("f")->call()); // int(42)
```

File round-trip, invalid bytes error test.

**Step 3: Build, test, commit**

```
git commit -m "Add module serialization tests"
```

---

### Task 20: Resource Controls

**Files:**
- Create: `tests/resource-fuel.phpt`
- Create: `tests/resource-epoch.phpt`
- Create: `tests/resource-memory-limit.phpt`

**Step 1: Write fuel exhaustion test**

```php
$config = new Wasm\Config();
$config->setConsumeFuel(true);
$engine = new Wasm\Engine($config);
$module = Wasm\Module::fromWat($engine,
    '(module (func (export "loop") (loop br 0)))'
);
$store = new Wasm\Store($engine);
$store->setFuel(1000);
$linker = new Wasm\Linker($engine);
$instance = $linker->instantiate($store, $module);
try {
    $instance->getFunc("loop")->call();
} catch (Wasm\ResourceLimitException $e) {
    var_dump($e->getTrapCode() === Wasm\TrapCode::OutOfFuel);
}
```

**Step 2: Write epoch interruption test**

```php
$config = new Wasm\Config();
$config->setEpochInterruption(true);
$engine = new Wasm\Engine($config);
// ... set deadline to 1, increment epoch, call infinite loop, catch Interrupt
```

**Step 3: Write memory limit test**

```php
// Set store limit to 1MB, try to grow memory beyond that
$store->setLimits(memory: 1024 * 1024);
```

**Step 4: Ensure `ResourceLimitException` is thrown for fuel/epoch**

In `php_wasm_throw_trap()`, check the trap code. If it's `WASMTIME_TRAP_CODE_OUT_OF_FUEL` or `WASMTIME_TRAP_CODE_INTERRUPT`, throw `ResourceLimitException` instead of `TrapException`.

**Step 5: Build, test, commit**

```
git commit -m "Add resource control tests (fuel, epochs, memory limits)"
```

---

### Task 21: TrapException Details

Ensure `TrapException::getTrapCode()` and `getWasmTrace()` work correctly with real traps.

**Files:**
- Modify: `wasm_exceptions.c` — finalize `php_wasm_throw_trap()` helper
- Create: `tests/trap-unreachable.phpt`
- Create: `tests/trap-memory-oob.phpt`
- Create: `tests/trap-stack-overflow.phpt`
- Create: `tests/trap-div-by-zero.phpt`
- Create: `tests/trap-wasm-trace.phpt`

**Step 1: Finalize `php_wasm_throw_trap()`**

This function:
1. Gets the trap message: `wasm_trap_message(trap, &message)`
2. Gets the trap code: `wasmtime_trap_code(trap, &code)` — maps to `TrapCode` enum
3. Gets the trace: `wasm_trap_trace(trap, &frames)` — iterate frames, create `FrameInfo` objects:
   - `wasm_frame_func_index(frame)` → funcIndex
   - `wasm_frame_module_offset(frame)` → moduleOffset
   - `wasmtime_frame_func_name(frame)` → funcName (nullable)
   - `wasmtime_frame_module_name(frame)` → moduleName (nullable)
4. Decides exception class: `ResourceLimitException` for OutOfFuel/Interrupt, `TrapException` for others
5. Creates the exception object, sets `trapCode` and `wasmTrace` properties, throws it
6. Deletes the trap: `wasm_trap_delete(trap)`

**Step 2: Write tests for each trap type**

Unreachable:
```php
$module = Wasm\Module::fromWat($engine, '(module (func (export "f") unreachable))');
// ... catch TrapException, check TrapCode::UnreachableCodeReached
```

Memory OOB:
```php
$module = Wasm\Module::fromWat($engine,
    '(module (memory 1) (func (export "f") (i32.load (i32.const 999999)) drop))'
);
```

Stack overflow (recursive call), integer division by zero.

WASM trace test — verify frame info:
```php
$module = Wasm\Module::fromWat($engine, '(module
    (func $inner unreachable)
    (func (export "outer") call $inner)
)');
// Call "outer", catch trap, check getWasmTrace() has 2 frames
```

**Step 3: Build, test, commit**

```
git commit -m "Add TrapException details with trap codes and WASM stack traces"
```

---

## Summary

| Phase | Tasks | What it delivers |
|-------|-------|------------------|
| 1. Foundation | 1-4 | Compiling skeleton, enums, exceptions, type classes |
| 2. Core Engine | 5-8 | Config, Engine, Module, Store |
| 3. Instantiation | 9-10 | Linker, Instance |
| 4. Exports | 11-14 | Func (with auto-conversion), Memory, Global_, Table |
| 5. Host Integration | 15-16 | Host functions, Caller |
| 6. WASI | 17-18 | WasiConfig, full WASI support |
| 7. Advanced | 19-21 | Serialization, resource controls, trap details |

After Task 11, the extension is usable for basic WASM embedding. After Task 18, it supports WASI programs. After Task 21, it's feature-complete per the design doc.
