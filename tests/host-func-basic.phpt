--TEST--
Linker::defineFunc basic host function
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
$store = new Store($engine);
$linker = new Linker($engine);

// Define a host function: add_ten(i32) -> i32
$type = new FuncType([ValType::I32], [ValType::I32]);
$linker->defineFunc("env", "add_ten", $type, function (int $x): int {
    return $x + 10;
});

// Module that imports and calls the host function
$module = Module::fromWat($engine, '(module
    (import "env" "add_ten" (func $add_ten (param i32) (result i32)))
    (func (export "call_add_ten") (param i32) (result i32)
        local.get 0
        call $add_ten)
)');

$instance = $linker->instantiate($store, $module);
$call = $instance->getFunc("call_add_ten");

var_dump($call->call(5));
var_dump($call->call(0));
var_dump($call->call(-3));
var_dump($call->call(100));

// Define a void host function (no params, no results)
$linker2 = new Linker($engine);
$sideEffect = false;
$voidType = new FuncType([], []);
$linker2->defineFunc("env", "do_nothing", $voidType, function () use (&$sideEffect) {
    $sideEffect = true;
});

$module2 = Module::fromWat($engine, '(module
    (import "env" "do_nothing" (func $do_nothing))
    (func (export "trigger")
        call $do_nothing)
)');

$store2 = new Store($engine);
$instance2 = $linker2->instantiate($store2, $module2);
$instance2->getFunc("trigger")->call();
var_dump($sideEffect);

// Define a host function with two params: multiply(i32, i32) -> i32
$linker3 = new Linker($engine);
$mulType = new FuncType([ValType::I32, ValType::I32], [ValType::I32]);
$linker3->defineFunc("env", "multiply", $mulType, function (int $a, int $b): int {
    return $a * $b;
});

$module3 = Module::fromWat($engine, '(module
    (import "env" "multiply" (func $mul (param i32 i32) (result i32)))
    (func (export "test_mul") (param i32 i32) (result i32)
        local.get 0
        local.get 1
        call $mul)
)');

$store3 = new Store($engine);
$instance3 = $linker3->instantiate($store3, $module3);
var_dump($instance3->getFunc("test_mul")->call(6, 7));
var_dump($instance3->getFunc("test_mul")->call(0, 999));

// defineFunc method signature via reflection
$ref = new ReflectionMethod(Linker::class, 'defineFunc');
var_dump($ref->getReturnType()->getName());
var_dump($ref->getNumberOfRequiredParameters());
?>
--EXPECT--
int(15)
int(10)
int(7)
int(110)
bool(true)
int(42)
int(0)
string(4) "void"
int(4)
