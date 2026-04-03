--TEST--
WASI stdout captured to file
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

$wat = '(module
    (import "wasi_snapshot_preview1" "fd_write"
        (func $fd_write (param i32 i32 i32 i32) (result i32)))
    (memory (export "memory") 1)
    (data (i32.const 8) "captured output")
    (func (export "_start")
        (i32.store (i32.const 0) (i32.const 8))
        (i32.store (i32.const 4) (i32.const 15))
        (drop (call $fd_write
            (i32.const 1)
            (i32.const 0)
            (i32.const 1)
            (i32.const 24)))
    )
)';

$module = Module::fromWat($engine, $wat);
$store = new Store($engine);

$tmpFile = tempnam(sys_get_temp_dir(), 'wasi_test_');
$wasi = new WasiConfig();
$wasi->setStdoutFile($tmpFile);
$store->setWasi($wasi);

$linker = new Linker($engine);
$linker->defineWasi();
$instance = $linker->instantiate($store, $module);
$instance->getFunc('_start')->call();

// Read and verify the captured output
$content = file_get_contents($tmpFile);
var_dump($content);

// Cleanup
unlink($tmpFile);
?>
--EXPECT--
string(15) "captured output"
