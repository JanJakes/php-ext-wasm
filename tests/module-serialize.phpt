--TEST--
Wasm\Module serialize/deserialize round-trip
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\Engine;
use Wasm\Module;

$engine = new Engine();

$module = Module::fromWat($engine, '(module (func (export "add") (param i32 i32) (result i32) local.get 0 local.get 1 i32.add))');

// serialize() returns a non-empty string
$bytes = $module->serialize();
var_dump(is_string($bytes));
var_dump(strlen($bytes) > 0);

// deserialize() reconstructs the module
$module2 = Module::deserialize($engine, $bytes);
var_dump($module2 instanceof Module);

// The deserialized module has the same exports
$exports = $module2->exports();
var_dump(isset($exports['add']));
var_dump($exports['add']['kind']);

// serializeToFile / deserializeFromFile round-trip
$tmp = tempnam(sys_get_temp_dir(), 'wasm_ser_');
$module->serializeToFile($tmp);
var_dump(filesize($tmp) > 0);

$module3 = Module::deserializeFromFile($engine, $tmp);
var_dump($module3 instanceof Module);
$exports3 = $module3->exports();
var_dump(isset($exports3['add']));

unlink($tmp);

echo "done\n";
?>
--EXPECT--
bool(true)
bool(true)
bool(true)
bool(true)
string(4) "func"
bool(true)
bool(true)
bool(true)
done
