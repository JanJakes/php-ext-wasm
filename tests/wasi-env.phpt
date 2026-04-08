--TEST--
WASI environment variables via environ_sizes_get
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
    (import "wasi_snapshot_preview1" "environ_sizes_get" (func $esz (param i32 i32) (result i32)))
    (memory (export "memory") 1)
    (func (export "_start")
        ;; environ_sizes_get(&count@0, &buf_size@4)
        (i32.store (i32.const 100)
            (call $esz (i32.const 0) (i32.const 4)))
    )
)';

$module = Module::fromWat($engine, $wat);
$store = new Store($engine);
$wasi = new WasiConfig();
$wasi->setEnv(["FOO" => "bar", "BAZ" => "qux"]);
$store->setWasi($wasi);
$linker = new Linker($engine);
$linker->defineWasi();
$instance = $linker->instantiate($store, $module);
$instance->getFunc("_start")->call();
$mem = $instance->getMemory("memory");

// Check return was success (0)
var_dump($mem->readI32(100) === 0);
// Count should be 2
var_dump($mem->readI32(0) === 2);
// Buffer size should be > 0
var_dump($mem->readI32(4) > 0);
echo "env OK\n";
?>
--EXPECT--
bool(true)
bool(true)
bool(true)
env OK
