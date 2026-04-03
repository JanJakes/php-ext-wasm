--TEST--
Wasm\Module throws CompileException on invalid input
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\Engine;
use Wasm\Module;
use Wasm\CompileException;

$engine = new Engine();

// Invalid binary
try {
    new Module($engine, 'not a wasm binary');
    echo "ERROR: should have thrown\n";
} catch (CompileException $e) {
    var_dump(true);
    var_dump(strlen($e->getMessage()) > 0);
}

// Invalid WAT
try {
    Module::fromWat($engine, 'not valid wat');
    echo "ERROR: should have thrown\n";
} catch (CompileException $e) {
    var_dump(true);
}

// CompileException extends Wasm\Exception
$ref = new ReflectionClass(CompileException::class);
var_dump($ref->getParentClass()->getName());

echo "done\n";
?>
--EXPECT--
bool(true)
bool(true)
bool(true)
string(14) "Wasm\Exception"
done
