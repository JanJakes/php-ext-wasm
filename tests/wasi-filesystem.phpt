--TEST--
WASI filesystem preopen accessible via fd_prestat_get
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\Engine;
use Wasm\Module;
use Wasm\Store;
use Wasm\Linker;
use Wasm\WasiConfig;
use Wasm\WasiDirPerms;
use Wasm\WasiFilePerms;

$tmpdir = sys_get_temp_dir() . '/wasm_test_' . getmypid();
mkdir($tmpdir, 0755);

$engine = new Engine();

$wat = '(module
    (import "wasi_snapshot_preview1" "fd_prestat_get" (func $prestat_get (param i32 i32) (result i32)))
    (import "wasi_snapshot_preview1" "fd_prestat_dir_name" (func $prestat_dir_name (param i32 i32 i32) (result i32)))
    (memory (export "memory") 1)
    (func (export "_start")
        ;; fd 3 is the first preopen. fd_prestat_get(3, buf@0) should return 0 (success)
        (i32.store (i32.const 100) (call $prestat_get (i32.const 3) (i32.const 0)))
        ;; The prestat type at offset 0 should be 0 (directory)
        ;; The prestat name length at offset 4 gives us the dir name length
    )
)';

$module = Module::fromWat($engine, $wat);
$store = new Store($engine);
$wasi = new WasiConfig();
$wasi->preopenDir($tmpdir, "/data", WasiDirPerms::All, WasiFilePerms::All);
$store->setWasi($wasi);
$linker = new Linker($engine);
$linker->defineWasi();
$instance = $linker->instantiate($store, $module);
$instance->getFunc("_start")->call();

$mem = $instance->getMemory("memory");

// fd_prestat_get return value (0 = success)
$result = $mem->readI32(100);
var_dump($result === 0);

// prestat type at offset 0 should be 0 (directory)
$type = $mem->readI32(0);
var_dump($type === 0);

echo "filesystem OK\n";

rmdir($tmpdir);
?>
--EXPECT--
bool(true)
bool(true)
filesystem OK
