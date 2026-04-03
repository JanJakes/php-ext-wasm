--TEST--
Wasm\Func::getType() returns FuncType reflecting the function signature
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\Engine;
use Wasm\Module;
use Wasm\Store;
use Wasm\Linker;
use Wasm\ValType;
use Wasm\FuncType;

$engine = new Engine();
$module = Module::fromWat($engine, '(module
    (func (export "add") (param i32 i32) (result i32)
        local.get 0
        local.get 1
        i32.add)
    (func (export "nop"))
    (func (export "f64_to_i64") (param f64) (result i64)
        local.get 0
        i64.trunc_f64_s)
)');

$store = new Store($engine);
$linker = new Linker($engine);
$instance = $linker->instantiate($store, $module);

// getType() returns a FuncType
$add = $instance->getFunc("add");
$type = $add->getType();
var_dump($type instanceof FuncType);

// Check params
$params = $type->getParams();
var_dump(count($params));
var_dump($params[0] === ValType::I32);
var_dump($params[1] === ValType::I32);

// Check results
$results = $type->getResults();
var_dump(count($results));
var_dump($results[0] === ValType::I32);

// Void function
$nop = $instance->getFunc("nop");
$type = $nop->getType();
var_dump(count($type->getParams()));
var_dump(count($type->getResults()));

// Mixed types
$f64_to_i64 = $instance->getFunc("f64_to_i64");
$type = $f64_to_i64->getType();
$params = $type->getParams();
$results = $type->getResults();
var_dump(count($params));
var_dump($params[0] === ValType::F64);
var_dump(count($results));
var_dump($results[0] === ValType::I64);

// Reflection check
$ref = new ReflectionClass(\Wasm\Func::class);
$callMethod = $ref->getMethod('call');
var_dump($callMethod->getReturnType()->getName());
var_dump($callMethod->isVariadic());

$getTypeMethod = $ref->getMethod('getType');
var_dump($getTypeMethod->getReturnType()->getName());
var_dump($getTypeMethod->getNumberOfRequiredParameters());
?>
--EXPECT--
bool(true)
int(2)
bool(true)
bool(true)
int(1)
bool(true)
int(0)
int(0)
int(1)
bool(true)
int(1)
bool(true)
string(5) "mixed"
bool(true)
string(13) "Wasm\FuncType"
int(0)
