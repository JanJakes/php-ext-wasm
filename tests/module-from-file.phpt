--TEST--
Wasm\Module::fromFile compiles from a .wasm file
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\Engine;
use Wasm\Module;
use Wasm\CompileException;

$engine = new Engine();

// Write a minimal WASM binary to a temp file
$tmp = tempnam(sys_get_temp_dir(), 'wasm_test_');
file_put_contents($tmp, "\x00\x61\x73\x6d\x01\x00\x00\x00");

$module = Module::fromFile($engine, $tmp);
var_dump($module instanceof Module);
unlink($tmp);

// Non-existent file triggers a CompileException
try {
    @Module::fromFile($engine, '/nonexistent/path/module.wasm');
    echo "ERROR: should have thrown\n";
} catch (CompileException $e) {
    var_dump(str_contains($e->getMessage(), 'Failed to open file'));
}

// fromFile is a static method
$ref = new ReflectionClass(Module::class);
$method = $ref->getMethod('fromFile');
var_dump($method->isStatic());
var_dump($method->getNumberOfRequiredParameters());

echo "done\n";
?>
--EXPECT--
bool(true)
bool(true)
bool(true)
int(2)
done
