# PHP ext/wasm

**Run WebAssembly inside PHP.** A PHP 8.4+ extension that embeds the
[Wasmtime](https://wasmtime.dev/) runtime and exposes core WebAssembly and
WASI Preview 1 through a small, `final`-class API in the `Wasm\` namespace.

Use it to sandbox untrusted code, run plugins written in any language that
compiles to WASM, cache precompiled modules for fast cold starts, or drive
WASI programs from PHP.

> **Status — 0.1.0 / early.** All 71 tests pass against Wasmtime 43. The API
> mirrors Wasmtime's C API concept-for-concept; minor refinements are still
> possible before a 1.0.

## Highlights

- **Direct Wasmtime mapping** — `Engine`, `Module`, `Store`, `Linker`, `Instance`, and `Func` / `Memory` / `Table` / `Global_` exports. No hidden facades.
- **Host functions as PHP closures**, with an optional `Wasm\Caller` argument for access to the invoking instance. Recursive host↔guest calls work.
- **WASI P1** — argv, env, stdin bytes, stdout/stderr (inherit or redirect-to-file), and preopened directories with per-directory/per-file permission flags. Read-only by default.
- **Resource control** — fuel metering, epoch interruption, and store limits on memory, tables, instances, and table elements.
- **Structured errors** — `CompileException`, `LinkException`, and `TrapException` with a `TrapCode` enum and full WASM stack traces. `ResourceLimitException` for fuel/epoch exhaustion.
- **Fast memory I/O** — raw `read`/`write` plus typed `readI32`/`writeF64`/… accessors that copy directly from the linear memory pointer.
- **Module caching** via `Module::serialize` / `deserialize`, with file-convenience variants.
- **Lifecycle safety** — child objects hold refcounted references to their parents across the entire Engine → Store → Instance → export chain, preventing use-after-free.

## Quick example

```php
<?php
use Wasm\{Engine, Module, Store, Linker, FuncType, ValType};

$engine = new Engine();
$linker = new Linker($engine);

// Expose a PHP closure as a WASM import.
$linker->defineFunc(
    'env', 'add_ten',
    new FuncType([ValType::I32], [ValType::I32]),
    fn (int $x): int => $x + 10,
);

$module = Module::fromWat($engine, <<<WAT
(module
  (import "env" "add_ten" (func $add_ten (param i32) (result i32)))
  (func (export "call_add_ten") (param i32) (result i32)
    local.get 0
    call $add_ten))
WAT);

$store    = new Store($engine);
$instance = $linker->instantiate($store, $module);

echo $instance->getFunc('call_add_ten')->call(5), "\n"; // 15
```

A WASI "hello world":

```php
<?php
use Wasm\{Engine, Module, Store, Linker, WasiConfig};

$engine = new Engine();
$module = Module::fromFile($engine, '/path/to/hello.wasm');

$wasi = new WasiConfig();
$wasi->inheritStdout();

$store = new Store($engine);
$store->setWasi($wasi);

$linker = new Linker($engine);
$linker->defineWasi();
$linker->instantiate($store, $module)->getFunc('_start')->call();
```

## Requirements

- **PHP 8.4** or newer (tested on 8.5)
- **Wasmtime C API 43.x** — grab the `wasmtime-v43.*-c-api.tar.xz` artifact
  for your platform from the
  [Wasmtime releases page](https://github.com/bytecodealliance/wasmtime/releases)
- Standard PHP extension build toolchain: `autoconf`, `make`, a C11 compiler

## Building

Extract the Wasmtime C API into `./wasmtime-c-api/`, or pass `--with-wasm=DIR`
to point at an existing install. `config.m4` also probes `/opt/homebrew` and
`/usr/local` automatically.

```sh
phpize
./configure                       # or: ./configure --with-wasm=/usr/local
make
make test
```

Load the resulting `modules/wasm.so` via `extension=` in `php.ini`, or with
`php -d extension=./modules/wasm.so …` for one-off runs.

## API surface

Every class lives under the `Wasm\` namespace, is `final`, and is
`@not-serializable`. The generated stub file
[`wasm.stub.php`](wasm.stub.php) is the canonical reference.

| Category   | Classes |
|------------|---------|
| Runtime    | `Config`, `Engine`, `Module`, `Store`, `Linker`, `Instance` |
| Exports    | `Func`, `Memory`, `Table`, `Global_` |
| Host calls | `Caller` *(only valid inside a host callback)* |
| WASI       | `WasiConfig`, `WasiDirPerms`, `WasiFilePerms` |
| Types      | `FuncType`, `GlobalType`, `ValType`, `OptLevel` |
| Errors     | `Exception`, `CompileException`, `LinkException`, `TrapException`, `ResourceLimitException`, `TrapCode`, `FrameInfo` |

### Value conversion

`Func::call()` arguments and host-function return values are validated against
the function's cached `FuncType` before crossing the boundary.

| WASM type   | PHP type              | Notes                                          |
|-------------|-----------------------|------------------------------------------------|
| `i32`       | `int`                 | Range-checked against `INT32_MIN..INT32_MAX`   |
| `i64`       | `int`                 | 64-bit PHP builds                              |
| `f32`       | `float`               | Truncated to f32 precision on input            |
| `f64`       | `float`               | Direct mapping                                 |
| `funcref`   | `Wasm\Func` \| `null` | Null ↔ null funcref                            |
| `externref` | —                     | Not yet supported — throws at the boundary     |
| `v128`      | —                     | Not yet supported — throws at the boundary     |

## Tests

```sh
make test
# or, against a prebuilt wasm.so:
php run-tests.php -d "extension=$PWD/modules/wasm.so" -q tests/
```

71 `.phpt` tests hit the real Wasmtime runtime — no mocks — covering
lifecycle and refcounting, compilation, instantiation, host functions
(including recursive host↔guest calls), memory I/O, tables, globals, WASI,
resource limits, every trap code, and module serialization.

## Design notes

The full design document and implementation plan live under
[`docs/plans/`](docs/plans/).

**Intentionally out of scope for 0.1.0:**

- The WebAssembly **Component Model** — the Wasmtime C API does not expose it yet.
- **`externref`** and **`v128`** values at the PHP boundary. (SIMD *execution* inside a module still works; only passing v128 values across the host boundary is unimplemented.)
- Using a single `Linker` with multiple active `Store`s — see the limitation comment on `Wasm\Linker::instantiate`.

## License

[MIT](LICENSE) © 2026 Jan Jakeš
