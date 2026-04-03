--TEST--
Wasm\GlobalType class structure via reflection
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\GlobalType;

$ref = new ReflectionClass(GlobalType::class);

// Final class
var_dump($ref->isFinal());

// Has expected methods
var_dump($ref->hasMethod('getValType'));
var_dump($ref->hasMethod('isMutable'));

// getValType returns Wasm\ValType
$m = $ref->getMethod('getValType');
var_dump($m->isPublic());
$rt = $m->getReturnType();
var_dump($rt->getName());

// isMutable returns bool
$m = $ref->getMethod('isMutable');
var_dump($m->isPublic());
$rt = $m->getReturnType();
var_dump($rt->getName());

// No public constructor — object_init_ex would set it up internally.
// Attempting to instantiate directly should work (create_object exists)
// but methods would throw because the internal pointer is null.
try {
    $gt = new GlobalType();
    $gt->getValType();
    echo "ERROR: should throw on uninitialized\n";
} catch (\Exception $e) {
    echo "uninitialized getValType: caught exception\n";
}

// Not cloneable
try {
    $gt = new GlobalType();
    clone $gt;
    echo "ERROR: should not be cloneable\n";
} catch (\Error $e) {
    var_dump(str_contains($e->getMessage(), 'uncloneable'));
}

// Not serializable
try {
    serialize(new GlobalType());
    echo "ERROR: should not be serializable\n";
} catch (\Exception $e) {
    var_dump(str_contains($e->getMessage(), 'Serialization'));
}
?>
--EXPECT--
bool(true)
bool(true)
bool(true)
bool(true)
string(12) "Wasm\ValType"
bool(true)
string(4) "bool"
uninitialized getValType: caught exception
bool(true)
bool(true)
