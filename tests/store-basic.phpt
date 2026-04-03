--TEST--
Wasm\Store construction and basic operations
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\Store;
use Wasm\Engine;

// Basic construction
$engine = new Engine();
$store = new Store($engine);
var_dump($store instanceof Store);

// Class is final
$ref = new ReflectionClass(Store::class);
var_dump($ref->isFinal());

// Not cloneable
try {
    clone $store;
    echo "ERROR: should not be cloneable\n";
} catch (\Error $e) {
    var_dump(str_contains($e->getMessage(), 'uncloneable'));
}

// Not serializable
try {
    serialize($store);
    echo "ERROR: should not be serializable\n";
} catch (\Exception $e) {
    var_dump(str_contains($e->getMessage(), 'Serialization'));
}

// Constructor requires Engine argument
$construct = $ref->getMethod('__construct');
var_dump($construct->getNumberOfRequiredParameters());

// Method signatures
$setFuel = $ref->getMethod('setFuel');
var_dump($setFuel->getReturnType()->getName());
var_dump($setFuel->getNumberOfRequiredParameters());

$getFuel = $ref->getMethod('getFuel');
var_dump($getFuel->getReturnType()->getName());
var_dump($getFuel->getNumberOfRequiredParameters());

$setEpoch = $ref->getMethod('setEpochDeadline');
var_dump($setEpoch->getReturnType()->getName());
var_dump($setEpoch->getNumberOfRequiredParameters());

$setLimits = $ref->getMethod('setLimits');
var_dump($setLimits->getReturnType()->getName());
var_dump($setLimits->getNumberOfRequiredParameters());
var_dump($setLimits->getNumberOfParameters());

// setLimits parameters are all nullable with null default
foreach ($setLimits->getParameters() as $param) {
    var_dump($param->getName() . ': ' . ($param->allowsNull() ? 'nullable' : 'required'));
}

// Multiple stores from same engine
$s1 = new Store($engine);
$s2 = new Store($engine);
unset($s1);
unset($s2);
echo "multiple stores: ok\n";

// Store keeps engine alive
$store3 = new Store(new Engine());
unset($store3);
echo "store lifetime: ok\n";
?>
--EXPECT--
bool(true)
bool(true)
bool(true)
bool(true)
int(1)
string(4) "void"
int(1)
string(3) "int"
int(0)
string(4) "void"
int(1)
string(4) "void"
int(0)
int(5)
string(16) "memory: nullable"
string(23) "tableElements: nullable"
string(19) "instances: nullable"
string(16) "tables: nullable"
string(18) "memories: nullable"
multiple stores: ok
store lifetime: ok
