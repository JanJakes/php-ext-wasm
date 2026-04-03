--TEST--
Wasm\Func::call() with multiple return values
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
    (func (export "swap") (param i32 i32) (result i32 i32)
        local.get 1
        local.get 0)
    (func (export "divmod") (param i32 i32) (result i32 i32)
        local.get 0
        local.get 1
        i32.div_u
        local.get 0
        local.get 1
        i32.rem_u)
    (func (export "multi_types") (param i32 f64) (result i32 f64)
        local.get 0
        local.get 1)
)');

$store = new Store($engine);
$linker = new Linker($engine);
$instance = $linker->instantiate($store, $module);

// Multiple returns come back as array
$swap = $instance->getFunc("swap");
$result = $swap->call(10, 20);
var_dump(is_array($result));
var_dump(count($result));
var_dump($result[0]);
var_dump($result[1]);

// Divmod
$divmod = $instance->getFunc("divmod");
$result = $divmod->call(17, 5);
var_dump($result[0]); // quotient
var_dump($result[1]); // remainder

// Mixed types in multi-return
$multi = $instance->getFunc("multi_types");
$result = $multi->call(42, 3.14);
var_dump($result[0]);
var_dump($result[1]);
?>
--EXPECT--
bool(true)
int(2)
int(20)
int(10)
int(3)
int(2)
int(42)
float(3.14)
