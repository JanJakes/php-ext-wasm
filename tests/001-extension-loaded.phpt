--TEST--
wasm extension is loaded
--EXTENSIONS--
wasm
--FILE--
<?php
var_dump(extension_loaded('wasm'));
$ext = new ReflectionExtension('wasm');
var_dump($ext->getVersion());
?>
--EXPECT--
bool(true)
string(5) "0.1.0"
