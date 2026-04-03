--TEST--
Wasm\Config consumed state and lifecycle
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\Config;
use Wasm\OptLevel;

// Creating and destroying multiple configs doesn't crash (no double-free)
for ($i = 0; $i < 10; $i++) {
    $config = new Config();
    $config->setConsumeFuel(true);
    $config->setEpochInterruption(true);
    unset($config);
}
echo "create/destroy loop: ok\n";

// Configs can be reassigned without leaking
$config = new Config();
$config->setWasmSIMD(true);
$config = new Config();
$config->setWasmThreads(true);
echo "reassignment: ok\n";

// Method signatures are correct
$ref = new ReflectionClass(Config::class);

$construct = $ref->getMethod('__construct');
var_dump($construct->getNumberOfRequiredParameters());

$setOpt = $ref->getMethod('setCraneliftOptLevel');
var_dump($setOpt->getNumberOfRequiredParameters());
var_dump($setOpt->getReturnType()->getName());

$setFuel = $ref->getMethod('setConsumeFuel');
var_dump($setFuel->getNumberOfRequiredParameters());
var_dump($setFuel->getReturnType()->getName());

$setEpoch = $ref->getMethod('setEpochInterruption');
var_dump($setEpoch->getNumberOfRequiredParameters());
var_dump($setEpoch->getReturnType()->getName());

$setSimd = $ref->getMethod('setWasmSIMD');
var_dump($setSimd->getNumberOfRequiredParameters());
var_dump($setSimd->getReturnType()->getName());

$setThreads = $ref->getMethod('setWasmThreads');
var_dump($setThreads->getNumberOfRequiredParameters());
var_dump($setThreads->getReturnType()->getName());

$setMem64 = $ref->getMethod('setWasmMemory64');
var_dump($setMem64->getNumberOfRequiredParameters());
var_dump($setMem64->getReturnType()->getName());
?>
--EXPECT--
create/destroy loop: ok
reassignment: ok
int(0)
int(1)
string(4) "void"
int(1)
string(4) "void"
int(1)
string(4) "void"
int(1)
string(4) "void"
int(1)
string(4) "void"
int(1)
string(4) "void"
