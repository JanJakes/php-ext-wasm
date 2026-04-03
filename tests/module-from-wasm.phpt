--TEST--
Wasm\Module::__construct compiles binary WASM
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\Engine;
use Wasm\Module;

$engine = new Engine();

// Minimal valid WASM binary: magic number + version + empty module
$wasm = "\x00\x61\x73\x6d\x01\x00\x00\x00";
$module = new Module($engine, $wasm);
var_dump($module instanceof Module);

// Constructor requires 2 parameters
$ref = new ReflectionClass(Module::class);
$ctor = $ref->getMethod('__construct');
var_dump($ctor->getNumberOfRequiredParameters());

echo "done\n";
?>
--EXPECT--
bool(true)
int(2)
done
