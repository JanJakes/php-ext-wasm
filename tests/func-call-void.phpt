--TEST--
Wasm\Func::call() with void return and no parameters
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
    (global $g (mut i32) (i32.const 0))
    (func (export "set_g") (param i32)
        local.get 0
        global.set $g)
    (func (export "get_g") (result i32)
        global.get $g)
    (func (export "nop"))
)');

$store = new Store($engine);
$linker = new Linker($engine);
$instance = $linker->instantiate($store, $module);

$set_g = $instance->getFunc("set_g");
$get_g = $instance->getFunc("get_g");
$nop = $instance->getFunc("nop");

// Void return is null
var_dump($set_g->call(42));
var_dump($get_g->call());

// No params, no return
var_dump($nop->call());
?>
--EXPECT--
NULL
int(42)
NULL
