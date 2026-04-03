--TEST--
Wasm\Memory typed accessors (i32, i64, f32, f64) roundtrip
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

// i32 roundtrip
$mem->writeI32(0, 42);
var_dump($mem->readI32(0));

$mem->writeI32(4, -1);
var_dump($mem->readI32(4));

$mem->writeI32(8, 2147483647);
var_dump($mem->readI32(8));

$mem->writeI32(12, -2147483648);
var_dump($mem->readI32(12));

// i64 roundtrip
$mem->writeI64(16, 0);
var_dump($mem->readI64(16));

$mem->writeI64(24, 9223372036854775807);
var_dump($mem->readI64(24));

$mem->writeI64(32, -1);
var_dump($mem->readI64(32));

// f32 roundtrip
$mem->writeF32(40, 3.14);
$f32 = $mem->readF32(40);
// f32 has limited precision; check it round-trips through float
var_dump(abs($f32 - 3.14) < 0.001);

$mem->writeF32(44, 0.0);
var_dump($mem->readF32(44));

$mem->writeF32(48, -1.5);
var_dump($mem->readF32(48));

// f64 roundtrip
$mem->writeF64(56, 3.141592653589793);
var_dump($mem->readF64(56));

$mem->writeF64(64, 0.0);
var_dump($mem->readF64(64));

$mem->writeF64(72, -2.718281828459045);
var_dump($mem->readF64(72));

// Non-zero aligned offsets
$mem->writeI32(3, 123456);
var_dump($mem->readI32(3));
?>
--EXPECT--
int(42)
int(-1)
int(2147483647)
int(-2147483648)
int(0)
int(9223372036854775807)
int(-1)
bool(true)
float(0)
float(-1.5)
float(3.141592653589793)
float(0)
float(-2.718281828459045)
int(123456)
