--TEST--
Wasm\Engine construction and basic operations
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\Engine;
use Wasm\Config;

// Default construction (no config)
$engine = new Engine();
var_dump($engine instanceof Engine);

// Construction with config
$config = new Config();
$config->setEpochInterruption(true);
$engine2 = new Engine($config);
var_dump($engine2 instanceof Engine);

// Construction with explicit null
$engine3 = new Engine(null);
var_dump($engine3 instanceof Engine);

// incrementEpoch does not throw
$engine->incrementEpoch();
$engine2->incrementEpoch();
echo "incrementEpoch: ok\n";

// Class is final
$ref = new ReflectionClass(Engine::class);
var_dump($ref->isFinal());

// Not cloneable
try {
    clone $engine;
    echo "ERROR: should not be cloneable\n";
} catch (\Error $e) {
    var_dump(str_contains($e->getMessage(), 'uncloneable'));
}

// Not serializable
try {
    serialize(new Engine());
    echo "ERROR: should not be serializable\n";
} catch (\Exception $e) {
    var_dump(str_contains($e->getMessage(), 'Serialization'));
}

// Method signatures
$construct = $ref->getMethod('__construct');
var_dump($construct->getNumberOfRequiredParameters());

$incEpoch = $ref->getMethod('incrementEpoch');
var_dump($incEpoch->getNumberOfRequiredParameters());
var_dump($incEpoch->getReturnType()->getName());

// Multiple engines can coexist
$e1 = new Engine();
$e2 = new Engine();
$e1->incrementEpoch();
$e2->incrementEpoch();
unset($e1);
unset($e2);
echo "multiple engines: ok\n";
?>
--EXPECT--
bool(true)
bool(true)
bool(true)
incrementEpoch: ok
bool(true)
bool(true)
bool(true)
int(0)
int(0)
string(4) "void"
multiple engines: ok
