--TEST--
Wasm\Func::call() with f32 parameters and return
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
    (func (export "addf32") (param f32 f32) (result f32)
        local.get 0
        local.get 1
        f32.add)
)');

$store = new Store($engine);
$linker = new Linker($engine);
$instance = $linker->instantiate($store, $module);

$addf32 = $instance->getFunc("addf32");

// Basic float addition (f32 has limited precision)
$result = $addf32->call(1.5, 2.5);
var_dump(is_float($result));
var_dump($result == 4.0);

// f32 precision: result comes back as double but with f32 precision
$result = $addf32->call(0.1, 0.2);
var_dump(is_float($result));
// f32 precision is about 7 significant digits
var_dump(abs($result - 0.3) < 0.0001);

// Integer coercion to float
$result = $addf32->call(1, 2);
var_dump($result == 3.0);
?>
--EXPECT--
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
