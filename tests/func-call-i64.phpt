--TEST--
Wasm\Func::call() with i64 parameters and return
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
    (func (export "add64") (param i64 i64) (result i64)
        local.get 0
        local.get 1
        i64.add)
)');

$store = new Store($engine);
$linker = new Linker($engine);
$instance = $linker->instantiate($store, $module);

$add64 = $instance->getFunc("add64");

// Basic
var_dump($add64->call(100, 200));

// Large values beyond i32 range
var_dump($add64->call(3000000000, 1000000000));

// Negative
var_dump($add64->call(-100, 50));
?>
--EXPECT--
int(300)
int(4000000000)
int(-50)
