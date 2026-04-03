--TEST--
Wasm\Global_::get() and set() with mutable and immutable globals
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
    (global (export "mut_i32") (mut i32) (i32.const 42))
    (global (export "const_i32") i32 (i32.const 100))
    (global (export "mut_f64") (mut f64) (f64.const 3.14))
    (global (export "mut_i64") (mut i64) (i64.const 9999999999))
    (global (export "mut_f32") (mut f32) (f32.const 2.5))
)');

$store = new Store($engine);
$linker = new Linker($engine);
$instance = $linker->instantiate($store, $module);

// Get initial values
$mut_i32 = $instance->getGlobal("mut_i32");
var_dump($mut_i32->get());

$const_i32 = $instance->getGlobal("const_i32");
var_dump($const_i32->get());

$mut_f64 = $instance->getGlobal("mut_f64");
var_dump($mut_f64->get());

$mut_i64 = $instance->getGlobal("mut_i64");
var_dump($mut_i64->get());

$mut_f32 = $instance->getGlobal("mut_f32");
var_dump($mut_f32->get());

// Set mutable i32
$mut_i32->set(99);
var_dump($mut_i32->get());

// Set mutable f64
$mut_f64->set(6.28);
var_dump($mut_f64->get());

// Set mutable i64
$mut_i64->set(123456789);
var_dump($mut_i64->get());

// Set mutable f32
$mut_f32->set(7.5);
var_dump($mut_f32->get());

// Cannot set immutable global
try {
    $const_i32->set(200);
    echo "ERROR: should have thrown\n";
} catch (\Wasm\Exception $e) {
    var_dump($e->getMessage());
}

// Const value unchanged
var_dump($const_i32->get());
?>
--EXPECTF--
int(42)
int(100)
float(3.14)
int(9999999999)
float(2.5)
int(99)
float(6.28)
int(123456789)
float(7.5)
string(27) "Cannot set immutable global"
int(100)
