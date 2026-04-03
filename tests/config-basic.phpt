--TEST--
Wasm\Config construction and setter calls
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\Config;
use Wasm\OptLevel;

// Basic construction
$config = new Config();
var_dump($config instanceof Config);

// setCraneliftOptLevel with each OptLevel
$config->setCraneliftOptLevel(OptLevel::None);
$config->setCraneliftOptLevel(OptLevel::Speed);
$config->setCraneliftOptLevel(OptLevel::SpeedAndSize);
echo "setCraneliftOptLevel: ok\n";

// setConsumeFuel
$config->setConsumeFuel(true);
$config->setConsumeFuel(false);
echo "setConsumeFuel: ok\n";

// setEpochInterruption
$config->setEpochInterruption(true);
$config->setEpochInterruption(false);
echo "setEpochInterruption: ok\n";

// setWasmSIMD
$config->setWasmSIMD(true);
$config->setWasmSIMD(false);
echo "setWasmSIMD: ok\n";

// setWasmThreads
$config->setWasmThreads(true);
$config->setWasmThreads(false);
echo "setWasmThreads: ok\n";

// setWasmMemory64
$config->setWasmMemory64(true);
$config->setWasmMemory64(false);
echo "setWasmMemory64: ok\n";

// Class is final
$ref = new ReflectionClass(Config::class);
var_dump($ref->isFinal());

// Not cloneable
try {
    clone $config;
    echo "ERROR: should not be cloneable\n";
} catch (\Error $e) {
    var_dump(str_contains($e->getMessage(), 'uncloneable'));
}

// Not serializable
try {
    serialize(new Config());
    echo "ERROR: should not be serializable\n";
} catch (\Exception $e) {
    var_dump(str_contains($e->getMessage(), 'Serialization'));
}

// Multiple configs can coexist
$c1 = new Config();
$c2 = new Config();
$c1->setConsumeFuel(true);
$c2->setEpochInterruption(true);
unset($c1);
unset($c2);
echo "multiple configs: ok\n";
?>
--EXPECT--
bool(true)
setCraneliftOptLevel: ok
setConsumeFuel: ok
setEpochInterruption: ok
setWasmSIMD: ok
setWasmThreads: ok
setWasmMemory64: ok
bool(true)
bool(true)
bool(true)
multiple configs: ok
