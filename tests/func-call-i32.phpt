--TEST--
Wasm\Func::call() with i32 parameters and return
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
    (func (export "add") (param i32 i32) (result i32)
        local.get 0
        local.get 1
        i32.add)
    (func (export "negate") (param i32) (result i32)
        i32.const 0
        local.get 0
        i32.sub)
)');

$store = new Store($engine);
$linker = new Linker($engine);
$instance = $linker->instantiate($store, $module);

$add = $instance->getFunc("add");
$negate = $instance->getFunc("negate");

// Basic addition
var_dump($add->call(2, 3));

// Zero
var_dump($add->call(0, 0));

// Negative numbers
var_dump($add->call(-10, 3));

// Negate
var_dump($negate->call(42));
var_dump($negate->call(-7));

// Max i32 boundary
var_dump($add->call(2147483646, 1));

// i32 overflow wraps in wasm
var_dump($add->call(2147483647, 1));

// Type coercion: float to int
var_dump($add->call(1.9, 2.1));

// Type coercion: string to int
var_dump($add->call("5", "3"));
?>
--EXPECT--
int(5)
int(0)
int(-7)
int(-42)
int(7)
int(2147483647)
int(-2147483648)
int(3)
int(8)
