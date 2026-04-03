--TEST--
Wasm\Global_::getType() returns GlobalType with correct type info
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\Engine;
use Wasm\Module;
use Wasm\Store;
use Wasm\Linker;
use Wasm\ValType;
use Wasm\GlobalType;

$engine = new Engine();
$module = Module::fromWat($engine, '(module
    (global (export "mut_i32") (mut i32) (i32.const 42))
    (global (export "const_i32") i32 (i32.const 100))
    (global (export "mut_f64") (mut f64) (f64.const 3.14))
)');

$store = new Store($engine);
$linker = new Linker($engine);
$instance = $linker->instantiate($store, $module);

// Mutable i32 global
$g = $instance->getGlobal("mut_i32");
$type = $g->getType();
var_dump($type instanceof GlobalType);
var_dump($type->getValType() === ValType::I32);
var_dump($type->isMutable());

// Const i32 global
$g = $instance->getGlobal("const_i32");
$type = $g->getType();
var_dump($type->getValType() === ValType::I32);
var_dump($type->isMutable());

// Mutable f64 global
$g = $instance->getGlobal("mut_f64");
$type = $g->getType();
var_dump($type->getValType() === ValType::F64);
var_dump($type->isMutable());

// Reflection: check method signatures
$ref = new ReflectionClass(\Wasm\Global_::class);

$get = $ref->getMethod('get');
var_dump($get->getReturnType()->getName());
var_dump($get->getNumberOfRequiredParameters());

$set = $ref->getMethod('set');
var_dump($set->getReturnType()->getName());
var_dump($set->getNumberOfRequiredParameters());

$getType = $ref->getMethod('getType');
var_dump($getType->getReturnType()->getName());
var_dump($getType->getNumberOfRequiredParameters());
?>
--EXPECT--
bool(true)
bool(true)
bool(true)
bool(true)
bool(false)
bool(true)
bool(true)
string(5) "mixed"
int(0)
string(4) "void"
int(1)
string(15) "Wasm\GlobalType"
int(0)
