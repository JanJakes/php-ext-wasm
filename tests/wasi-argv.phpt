--TEST--
WASI argv passing via args_get
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\Engine;
use Wasm\Module;
use Wasm\Store;
use Wasm\Linker;
use Wasm\WasiConfig;

$engine = new Engine();

// This module uses args_sizes_get and args_get to read argv,
// then writes argv[1] to stdout using fd_write.
$wat = '(module
    (import "wasi_snapshot_preview1" "args_sizes_get"
        (func $args_sizes_get (param i32 i32) (result i32)))
    (import "wasi_snapshot_preview1" "args_get"
        (func $args_get (param i32 i32) (result i32)))
    (import "wasi_snapshot_preview1" "fd_write"
        (func $fd_write (param i32 i32 i32 i32) (result i32)))
    (memory (export "memory") 1)
    (func (export "_start")
        ;; args_sizes_get: store argc at 0, total size at 4
        (drop (call $args_sizes_get (i32.const 0) (i32.const 4)))

        ;; args_get: argv pointers at 256, string data at 512
        (drop (call $args_get (i32.const 256) (i32.const 512)))

        ;; argv[1] pointer is at offset 256+4=260
        ;; We need to compute strlen of argv[1] to write it.
        ;; For simplicity, we know argv[1] = "world" (5 bytes).

        ;; Set up iovec: base = argv[1] ptr, len = 5
        (i32.store (i32.const 100) (i32.load (i32.const 260)))
        (i32.store (i32.const 104) (i32.const 5))

        ;; fd_write(fd=1, iovs=100, iovs_len=1, nwritten=108)
        (drop (call $fd_write
            (i32.const 1)
            (i32.const 100)
            (i32.const 1)
            (i32.const 108)))
    )
)';

$module = Module::fromWat($engine, $wat);
$store = new Store($engine);

$wasi = new WasiConfig();
$wasi->setArgv(['hello', 'world']);
$wasi->inheritStdout();
$store->setWasi($wasi);

$linker = new Linker($engine);
$linker->defineWasi();
$instance = $linker->instantiate($store, $module);
$instance->getFunc('_start')->call();
?>
--EXPECT--
world
