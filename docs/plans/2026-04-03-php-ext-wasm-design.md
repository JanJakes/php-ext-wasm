# PHP ext/wasm Design Document

A PHP extension for embedding WebAssembly via Wasmtime.

## Goals

- General-purpose WASM embedding for PHP — the primary priority
- Core-quality code suitable for eventual inclusion in php-src
- High test coverage
- Supports workload acceleration, plugin systems, and sandboxed execution

## Decisions

- **Runtime:** Wasmtime (Bytecode Alliance, stable C API, leading WASI implementation)
- **Language:** C (required for PHP core inclusion)
- **PHP version:** 8.4+
- **Extension name:** `wasm` (namespace `\Wasm\*`)
- **API style:** Full exposure of Wasmtime concepts, no convenience facades
- **Value conversion:** Automatic PHP ↔ WASM conversion with type validation against function signatures
- **Host functions:** Closure-based with optional `Wasm\Caller` first argument
- **Memory access:** Raw bytes (`read`/`write`) + typed accessors (`readI32`, etc.)
- **Error handling:** Exception hierarchy with `TrapCode` enum and WASM stack traces
- **Resource control:** Fuel, epoch interruption, and store limiter (memory, tables, instances)
- **Module caching:** Serialize/deserialize with file convenience variants
- **WASI:** Full permission control on preopened directories, secure-by-default (read-only)
- **Lifecycle:** Explicit engine management, no global state
- **Thread safety:** Engine is thread-safe (shared across requests in ZTS), Store is per-request
- **Component Model:** Deferred (C API doesn't support it yet), core wasm + WASI P1 initially

## Class Hierarchy

```
Wasm\Config          → configures engine features (fuel, SIMD, etc.)
Wasm\Engine          → compilation environment, owns config
Wasm\Module          → compiled WASM, belongs to an engine
Wasm\Store           → execution state, belongs to an engine
Wasm\Linker          → import resolver, belongs to an engine
Wasm\Instance        → instantiated module within a store
Wasm\Func            → function (exported or host-defined)
Wasm\Memory          → linear memory
Wasm\Table           → table of references
Wasm\Global_         → global variable (trailing underscore: Global is reserved)
Wasm\Caller          → temporary context in host function callbacks
Wasm\WasiConfig      → WASI environment configuration
Wasm\FuncType        → function signature (params → results)
Wasm\GlobalType      → global variable type
Wasm\FrameInfo       → WASM stack frame in trap traces
Wasm\ValType         → enum: I32, I64, F32, F64, FuncRef, ExternRef
Wasm\OptLevel        → enum: None, Speed, SpeedAndSize
Wasm\TrapCode        → enum: StackOverflow, MemoryOutOfBounds, Unreachable, etc.
Wasm\WasiDirPerms    → flag enum for directory permissions
Wasm\WasiFilePerms   → flag enum for file permissions
```

### Ownership

- `Engine` is independent, reference-counted.
- `Module` and `Linker` hold a reference to their engine.
- `Store` holds a reference to its engine.
- `Instance`, `Func`, `Memory`, `Table`, `Global_` hold a reference to their store.
- `Caller` is not user-constructable — only passed into host function closures, invalid outside the callback.

All objects are freed when their PHP refcount hits zero. The reference chain prevents use-after-free.

## API Surface

### Wasm\Config

```php
final class Config {
    public function __construct();
    public function setCraneliftOptLevel(OptLevel $level): void;
    public function setConsumeFuel(bool $enable): void;
    public function setEpochInterruption(bool $enable): void;
    public function setWasmSIMD(bool $enable): void;
    public function setWasmThreads(bool $enable): void;
    public function setWasmMemory64(bool $enable): void;
}
```

### Wasm\Engine

```php
final class Engine {
    public function __construct(?Config $config = null);
    public function incrementEpoch(): void;
}
```

### Wasm\Module

```php
final class Module {
    public function __construct(Engine $engine, string $wasm);
    public static function fromFile(Engine $engine, string $path): self;
    public static function fromWat(Engine $engine, string $wat): self;
    public function serialize(): string;
    public function serializeToFile(string $path): void;
    public static function deserialize(Engine $engine, string $bytes): self;
    public static function deserializeFromFile(Engine $engine, string $path): self;
    public function exports(): array;
    public function imports(): array;
}
```

### Wasm\Store

```php
final class Store {
    public function __construct(Engine $engine);
    public function setFuel(int $fuel): void;
    public function getFuel(): int;
    public function setEpochDeadline(int $ticksBeyondCurrent): void;
    public function setLimits(
        ?int $memory = null,
        ?int $tableElements = null,
        ?int $instances = null,
        ?int $tables = null,
        ?int $memories = null,
    ): void;
    public function setWasi(WasiConfig $wasi): void;
}
```

### Wasm\Linker

```php
final class Linker {
    public function __construct(Engine $engine);
    public function defineFunc(
        string $module,
        string $name,
        FuncType $type,
        Closure $callback,
    ): void;
    public function defineWasi(): void;
    public function instantiate(Store $store, Module $module): Instance;
}
```

### Wasm\Instance

```php
final class Instance {
    public function getFunc(string $name): ?Func;
    public function getMemory(string $name): ?Memory;
    public function getTable(string $name): ?Table;
    public function getGlobal(string $name): ?Global_;
}
```

### Wasm\Func

```php
final class Func {
    public function call(mixed ...$args): mixed;
    public function getType(): FuncType;
}
```

### Wasm\Memory

```php
final class Memory {
    public function read(int $offset, int $length): string;
    public function write(int $offset, string $data): void;
    public function readI32(int $offset): int;
    public function writeI32(int $offset, int $value): void;
    public function readI64(int $offset): int;
    public function writeI64(int $offset, int $value): void;
    public function readF32(int $offset): float;
    public function writeF32(int $offset, float $value): void;
    public function readF64(int $offset): float;
    public function writeF64(int $offset, float $value): void;
    public function size(): int;
    public function grow(int $deltaPages): int;
}
```

### Wasm\Table

```php
final class Table {
    public function get(int $index): mixed;
    public function set(int $index, mixed $value): void;
    public function size(): int;
    public function grow(int $delta, mixed $init): int;
}
```

### Wasm\Global_

```php
final class Global_ {
    public function get(): mixed;
    public function set(mixed $value): void;
    public function getType(): GlobalType;
}
```

### Wasm\Caller

```php
final class Caller {
    public function getExport(string $name): Func|Memory|Table|Global_|null;
}
```

### Wasm\WasiConfig

```php
final class WasiConfig {
    public function __construct();
    public function setArgv(array $args): void;
    public function setEnv(array $env): void;
    public function setStdinBytes(string $data): void;
    public function inheritStdin(): void;
    public function inheritStdout(): void;
    public function inheritStderr(): void;
    public function setStdoutFile(string $path): void;
    public function setStderrFile(string $path): void;
    public function preopenDir(
        string $hostPath,
        string $guestPath,
        WasiDirPerms $dirPerms = WasiDirPerms::Read,
        WasiFilePerms $filePerms = WasiFilePerms::Read,
    ): void;
}
```

## Type System

### Enums

```php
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
```

### Support types

```php
final class FuncType {
    public function __construct(array $params, array $results);
    public function getParams(): array;
    public function getResults(): array;
}

final class GlobalType {
    public function getValType(): ValType;
    public function isMutable(): bool;
}

final class FrameInfo {
    public function getModuleName(): ?string;
    public function getFuncName(): ?string;
    public function getFuncIndex(): int;
    public function getModuleOffset(): int;
}
```

### Exception hierarchy

```php
class Exception extends \Exception {}
class CompileException extends Exception {}
class LinkException extends Exception {}
class TrapException extends Exception {
    public function getTrapCode(): TrapCode;
    public function getWasmTrace(): array; // FrameInfo[]
}
class ResourceLimitException extends TrapException {}
```

## Value Conversion

| WASM type   | PHP type      | Notes                                          |
|-------------|---------------|-------------------------------------------------|
| i32         | int           | Always fits                                     |
| i64         | int           | Fits on 64-bit; throw on 32-bit overflow        |
| f32         | float         | Truncated to f32 precision on input             |
| f64         | float         | Direct mapping                                  |
| funcref     | Wasm\Func     | Object representation                           |
| externref   | mixed         | Round-trips any PHP value                       |
| v128        | —             | Throws at boundary (deferred, rare in practice) |

Inputs are validated against the function's cached `FuncType`.

## Performance Notes

These are internal implementation details, not user-facing:

- `Func` caches its `FuncType` in the C struct — no re-allocation on each `call()`
- `call()` stack-allocates `wasmtime_val_t` arrays for small argument counts
- Host function callbacks store the Closure + FuncType in the `env` pointer — single struct, no lookups
- `Memory::read()`/`write()` use direct `memcpy` from `wasmtime_memory_data()` pointer
- Typed accessors (`readI32`, etc.) read directly from the memory pointer, no intermediate PHP string
- Each export object caches `wasmtime_context_t*` to minimize pointer chasing

## Testing Strategy

All tests use PHP's standard `.phpt` format. No mocks — every test hits the real Wasmtime runtime. Test WASM modules are written in WAT for readability, compiled via `Module::fromWat()`.

**Test categories:**

1. Lifecycle — object creation, destruction, refcounting, use-after-free prevention
2. Compilation — valid WASM, invalid WASM, WAT parsing, file loading
3. Instantiation — linking, missing imports, type mismatches
4. Execution — call exports with all value types, multiple returns, host functions, Caller access
5. Memory — read/write, typed accessors, bounds checking, grow
6. WASI — argv, env, stdout capture, filesystem preopens, permission enforcement
7. Resource limits — fuel exhaustion, epoch interruption, memory limits
8. Error handling — every TrapCode, CompileException, LinkException
9. Serialization — serialize/deserialize round-trip, version mismatch detection
10. Edge cases — zero-length memory reads, empty modules, recursive host calls

## Project Structure

```
ext/wasm/
├── config.m4
├── php_wasm.h
├── php_wasm.c
├── wasm_config.c
├── wasm_engine.c
├── wasm_module.c
├── wasm_store.c
├── wasm_linker.c
├── wasm_instance.c
├── wasm_func.c
├── wasm_memory.c
├── wasm_table.c
├── wasm_global.c
├── wasm_caller.c
├── wasm_wasi_config.c
├── wasm_types.c
├── wasm_enums.c
├── wasm_exceptions.c
├── wasm.stub.php
├── wasm_arginfo.h
└── tests/
    └── *.phpt
```
