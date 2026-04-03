--TEST--
Linker::defineFunc with all value types (i32, i64, f32, f64)
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\Engine;
use Wasm\Module;
use Wasm\Store;
use Wasm\Linker;
use Wasm\FuncType;
use Wasm\ValType;

$engine = new Engine();
$linker = new Linker($engine);

// i64 -> i64
$linker->defineFunc("env", "inc_i64", new FuncType([ValType::I64], [ValType::I64]),
    function (int $x): int { return $x + 1; });

// f32 -> f32
$linker->defineFunc("env", "double_f32", new FuncType([ValType::F32], [ValType::F32]),
    function (float $x): float { return $x * 2.0; });

// f64 -> f64
$linker->defineFunc("env", "negate_f64", new FuncType([ValType::F64], [ValType::F64]),
    function (float $x): float { return -$x; });

// i32 -> i32 (identity)
$linker->defineFunc("env", "id_i32", new FuncType([ValType::I32], [ValType::I32]),
    function (int $x): int { return $x; });

$module = Module::fromWat($engine, '(module
    (import "env" "inc_i64" (func $inc_i64 (param i64) (result i64)))
    (import "env" "double_f32" (func $double_f32 (param f32) (result f32)))
    (import "env" "negate_f64" (func $negate_f64 (param f64) (result f64)))
    (import "env" "id_i32" (func $id_i32 (param i32) (result i32)))

    (func (export "test_i64") (param i64) (result i64)
        local.get 0
        call $inc_i64)
    (func (export "test_f32") (param f32) (result f32)
        local.get 0
        call $double_f32)
    (func (export "test_f64") (param f64) (result f64)
        local.get 0
        call $negate_f64)
    (func (export "test_i32") (param i32) (result i32)
        local.get 0
        call $id_i32)
)');

$store = new Store($engine);
$instance = $linker->instantiate($store, $module);

// i64
var_dump($instance->getFunc("test_i64")->call(99));

// f32 (precision is limited)
$f32_result = $instance->getFunc("test_f32")->call(1.5);
var_dump(abs($f32_result - 3.0) < 0.001);

// f64
$f64_result = $instance->getFunc("test_f64")->call(3.14);
var_dump(abs($f64_result - (-3.14)) < 0.0001);

// i32
var_dump($instance->getFunc("test_i32")->call(42));
?>
--EXPECT--
int(100)
bool(true)
bool(true)
int(42)
