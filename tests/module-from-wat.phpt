--TEST--
Wasm\Module::fromWat compiles WAT to a Module
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\Engine;
use Wasm\Module;

$engine = new Engine();

// Compile a minimal module from WAT
$module = Module::fromWat($engine, '(module)');
var_dump($module instanceof Module);

// Module with a function
$module2 = Module::fromWat($engine, '(module (func (export "add") (param i32 i32) (result i32) local.get 0 local.get 1 i32.add))');
var_dump($module2 instanceof Module);

// Class is final
$ref = new ReflectionClass(Module::class);
var_dump($ref->isFinal());

// Not cloneable
try {
    clone $module;
    echo "ERROR: should not be cloneable\n";
} catch (\Error $e) {
    var_dump(str_contains($e->getMessage(), 'uncloneable'));
}

// Not serializable
try {
    serialize($module);
    echo "ERROR: should not be serializable\n";
} catch (\Exception $e) {
    var_dump(str_contains($e->getMessage(), 'Serialization'));
}

// fromWat is a static method
$method = $ref->getMethod('fromWat');
var_dump($method->isStatic());
var_dump($method->getNumberOfRequiredParameters());

echo "done\n";
?>
--EXPECT--
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
int(2)
done
