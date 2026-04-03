--TEST--
Wasm\Linker construction and instantiation
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\Engine;
use Wasm\Module;
use Wasm\Store;
use Wasm\Linker;
use Wasm\Instance;

// Basic construction
$engine = new Engine();
$linker = new Linker($engine);
var_dump($linker instanceof Linker);

// Class is final
$ref = new ReflectionClass(Linker::class);
var_dump($ref->isFinal());

// Not cloneable
try {
    clone $linker;
    echo "ERROR: should not be cloneable\n";
} catch (\Error $e) {
    var_dump(str_contains($e->getMessage(), 'uncloneable'));
}

// Not serializable
try {
    serialize($linker);
    echo "ERROR: should not be serializable\n";
} catch (\Exception $e) {
    var_dump(str_contains($e->getMessage(), 'Serialization'));
}

// Constructor requires Engine argument
$construct = $ref->getMethod('__construct');
var_dump($construct->getNumberOfRequiredParameters());

// defineWasi method exists and returns void
$defineWasi = $ref->getMethod('defineWasi');
var_dump($defineWasi->getReturnType()->getName());

// instantiate method signature
$instantiate = $ref->getMethod('instantiate');
var_dump($instantiate->getReturnType()->getName());
var_dump($instantiate->getNumberOfRequiredParameters());

// Instantiate a simple module
$module = Module::fromWat($engine,
    '(module (func (export "f") (result i32) i32.const 42))');
$store = new Store($engine);
$instance = $linker->instantiate($store, $module);
var_dump($instance instanceof Instance);

// defineWasi works without error
$linker2 = new Linker($engine);
$linker2->defineWasi();
echo "defineWasi: ok\n";

// Instantiation error (missing imports) throws LinkException
$importModule = Module::fromWat($engine,
    '(module (import "env" "missing_fn" (func)))');
$store2 = new Store($engine);
$linker3 = new Linker($engine);
try {
    $linker3->instantiate($store2, $importModule);
    echo "ERROR: should have thrown\n";
} catch (\Wasm\LinkException $e) {
    var_dump(str_contains($e->getMessage(), 'missing_fn') || str_contains($e->getMessage(), 'unknown import'));
}
?>
--EXPECT--
bool(true)
bool(true)
bool(true)
bool(true)
int(1)
string(4) "void"
string(13) "Wasm\Instance"
int(2)
bool(true)
defineWasi: ok
bool(true)
