--TEST--
WASI hello world: fd_write to stdout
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

// WAT module that uses fd_write to print "hello\n" to stdout (fd 1)
$wat = '(module
    (import "wasi_snapshot_preview1" "fd_write"
        (func $fd_write (param i32 i32 i32 i32) (result i32)))
    (memory (export "memory") 1)
    ;; String data at offset 100
    (data (i32.const 100) "hello\n")
    (func (export "_start")
        ;; iovec at address 0: ptr=100, len=6
        (i32.store (i32.const 0) (i32.const 100))
        (i32.store (i32.const 4) (i32.const 6))
        ;; fd_write(fd=1, iovs=0, iovs_len=1, nwritten=8)
        (drop (call $fd_write
            (i32.const 1)
            (i32.const 0)
            (i32.const 1)
            (i32.const 8)))
    )
)';

$module = Module::fromWat($engine, $wat);
$store = new Store($engine);

$wasi = new WasiConfig();
$wasi->inheritStdout();
$store->setWasi($wasi);

$linker = new Linker($engine);
$linker->defineWasi();
$instance = $linker->instantiate($store, $module);
$instance->getFunc('_start')->call();
?>
--EXPECT--
hello
