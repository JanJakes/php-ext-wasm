--TEST--
Child objects keep parent objects alive via refcounting
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\Engine;
use Wasm\Module;
use Wasm\Store;
use Wasm\Linker;

$engine = new Engine();
$module = Module::fromWat($engine, '(module
    (memory (export "memory") 1)
    (global (export "g") (mut i32) (i32.const 42))
    (func (export "add") (param i32 i32) (result i32) local.get 0 local.get 1 i32.add)
)');
$store = new Store($engine);
$linker = new Linker($engine);
$instance = $linker->instantiate($store, $module);

// Get exports
$func = $instance->getFunc("add");
$mem = $instance->getMemory("memory");
$global = $instance->getGlobal("g");

// Drop everything except the exports — they should keep the store/engine alive
unset($engine, $module, $store, $linker, $instance);

// These must still work
var_dump($func->call(10, 20));
$mem->writeI32(0, 99);
var_dump($mem->readI32(0));
var_dump($global->get());
echo "All OK\n";
?>
--EXPECT--
int(30)
int(99)
int(42)
All OK
