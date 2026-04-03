--TEST--
Wasm\TrapException methods and properties
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\TrapException;

// Verify methods exist via reflection
$ref = new ReflectionClass(TrapException::class);
var_dump($ref->hasMethod('getTrapCode'));
var_dump($ref->hasMethod('getWasmTrace'));

// Verify getTrapCode return type
$method = $ref->getMethod('getTrapCode');
$returnType = $method->getReturnType();
var_dump($returnType instanceof ReflectionNamedType);
var_dump($returnType->getName() === 'Wasm\TrapCode');
var_dump($returnType->allowsNull());

// Verify getWasmTrace return type
$method = $ref->getMethod('getWasmTrace');
$returnType = $method->getReturnType();
var_dump($returnType instanceof ReflectionNamedType);
var_dump($returnType->getName() === 'array');
var_dump($returnType->allowsNull());

// Verify protected properties exist
var_dump($ref->hasProperty('trapCode'));
var_dump($ref->hasProperty('wasmTrace'));
var_dump($ref->getProperty('trapCode')->isProtected());
var_dump($ref->getProperty('wasmTrace')->isProtected());

// Default property values are null, so methods return null
$e = new TrapException('test trap');
var_dump($e->getTrapCode());
var_dump($e->getWasmTrace());
?>
--EXPECT--
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(false)
bool(true)
bool(true)
bool(true)
bool(true)
NULL
NULL
