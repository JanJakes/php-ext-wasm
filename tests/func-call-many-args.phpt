--TEST--
Wasm\Func::call() with >8 parameters (heap allocation path)
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\Engine;
use Wasm\Module;
use Wasm\Store;
use Wasm\Linker;

$engine = new Engine();
$wat = '(module (func (export "sum10")
    (param i32 i32 i32 i32 i32 i32 i32 i32 i32 i32)
    (result i32)
    local.get 0 local.get 1 i32.add
    local.get 2 i32.add local.get 3 i32.add
    local.get 4 i32.add local.get 5 i32.add
    local.get 6 i32.add local.get 7 i32.add
    local.get 8 i32.add local.get 9 i32.add
))';
$module = Module::fromWat($engine, $wat);
$store = new Store($engine);
$linker = new Linker($engine);
$instance = $linker->instantiate($store, $module);
$result = $instance->getFunc("sum10")->call(1, 2, 3, 4, 5, 6, 7, 8, 9, 10);
var_dump($result);
?>
--EXPECT--
int(55)
