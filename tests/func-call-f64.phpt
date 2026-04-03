--TEST--
Wasm\Func::call() with f64 parameters and return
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
    (func (export "addf64") (param f64 f64) (result f64)
        local.get 0
        local.get 1
        f64.add)
    (func (export "mulf64") (param f64 f64) (result f64)
        local.get 0
        local.get 1
        f64.mul)
)');

$store = new Store($engine);
$linker = new Linker($engine);
$instance = $linker->instantiate($store, $module);

$addf64 = $instance->getFunc("addf64");
$mulf64 = $instance->getFunc("mulf64");

// Basic
var_dump($addf64->call(1.5, 2.5));

// f64 matches PHP double precision
var_dump($addf64->call(0.1, 0.2));

// Multiplication
var_dump($mulf64->call(3.0, 4.0));

// Large values
$result = $addf64->call(1e100, 2e100);
var_dump(abs($result - 3e100) / 3e100 < 1e-15);
?>
--EXPECT--
float(4)
float(0.30000000000000004)
float(12)
bool(true)
