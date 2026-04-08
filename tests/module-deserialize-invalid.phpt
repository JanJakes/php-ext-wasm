--TEST--
Module::deserialize and deserializeFromFile with invalid data
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\Engine;
use Wasm\Module;
use Wasm\CompileException;
use Wasm\Exception;

$engine = new Engine();

// Invalid bytes to deserialize
try {
    Module::deserialize($engine, "invalid garbage bytes");
    echo "ERROR: should have thrown\n";
} catch (CompileException $e) {
    echo "caught CompileException\n";
} catch (Exception $e) {
    echo "caught Exception: " . $e->getMessage() . "\n";
}

// deserializeFromFile with invalid file contents
$tmp = tempnam(sys_get_temp_dir(), 'wasm_test');
file_put_contents($tmp, "not a valid module");
try {
    Module::deserializeFromFile($engine, $tmp);
    echo "ERROR: should have thrown\n";
} catch (Exception $e) {
    echo "caught file Exception\n";
}
unlink($tmp);

// deserializeFromFile with nonexistent file
try {
    Module::deserializeFromFile($engine, '/nonexistent/path/module.bin');
    echo "ERROR: should have thrown\n";
} catch (Exception $e) {
    echo "caught nonexistent\n";
}
?>
--EXPECT--
caught CompileException
caught file Exception
caught nonexistent
