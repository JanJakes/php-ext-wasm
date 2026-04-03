--TEST--
Wasm\Memory::read() and write() string roundtrip
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\Engine;
use Wasm\Module;
use Wasm\Store;
use Wasm\Linker;

$engine = new Engine();
$module = Module::fromWat($engine, '(module (memory (export "memory") 1))');
$store = new Store($engine);
$linker = new Linker($engine);
$instance = $linker->instantiate($store, $module);
$mem = $instance->getMemory("memory");

// Write and read back a string
$mem->write(0, "Hello, Wasm!");
var_dump($mem->read(0, 12));

// Write at offset
$mem->write(100, "offset data");
var_dump($mem->read(100, 11));

// Overwrite partial
$mem->write(0, "Goodbye");
var_dump($mem->read(0, 12));

// Read zero length
var_dump($mem->read(0, 0));

// Write empty string
$mem->write(0, "");
var_dump($mem->read(0, 7));

// Binary data
$mem->write(200, "\x00\x01\x02\xFF\xFE");
var_dump(bin2hex($mem->read(200, 5)));
?>
--EXPECT--
string(12) "Hello, Wasm!"
string(11) "offset data"
string(12) "GoodbyeWasm!"
string(0) ""
string(7) "Goodbye"
string(10) "000102fffe"
