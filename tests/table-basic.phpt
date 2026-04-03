--TEST--
Wasm\Table get/set/size/grow with funcref table
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\Engine;
use Wasm\Module;
use Wasm\Store;
use Wasm\Linker;

$engine = new Engine();
$module = Module::fromWat($engine, '(module
    (func $f (export "f") (result i32) i32.const 42)
    (func $g (export "g") (result i32) i32.const 99)
    (table (export "table") 10 funcref)
    (elem (i32.const 0) func $f)
)');

$store = new Store($engine);
$linker = new Linker($engine);
$instance = $linker->instantiate($store, $module);

$table = $instance->getTable("table");

// Size
var_dump($table->size());

// Get funcref at index 0 (initialized by elem segment)
$func = $table->get(0);
var_dump($func instanceof \Wasm\Func);
var_dump($func->call());

// Get null funcref at uninitialized index
$val = $table->get(1);
var_dump($val);

// Set a funcref
$g = $instance->getFunc("g");
$table->set(1, $g);
$func = $table->get(1);
var_dump($func instanceof \Wasm\Func);
var_dump($func->call());

// Set null funcref
$table->set(1, null);
var_dump($table->get(1));

// Out of bounds get
try {
    $table->get(100);
    echo "ERROR: should have thrown\n";
} catch (\Wasm\Exception $e) {
    var_dump($e->getMessage());
}

// Out of bounds set
try {
    $table->set(100, null);
    echo "ERROR: should have thrown\n";
} catch (\Wasm\Exception $e) {
    echo "set out of bounds: caught\n";
}

// Negative index get
try {
    $table->get(-1);
    echo "ERROR: should have thrown\n";
} catch (\Wasm\Exception $e) {
    var_dump($e->getMessage());
}

// Grow
$prev = $table->grow(5, null);
var_dump($prev);
var_dump($table->size());

// Reflection
$ref = new ReflectionClass(\Wasm\Table::class);

$get = $ref->getMethod('get');
var_dump($get->getReturnType()->getName());
var_dump($get->getNumberOfRequiredParameters());

$set = $ref->getMethod('set');
var_dump($set->getReturnType()->getName());
var_dump($set->getNumberOfRequiredParameters());

$size = $ref->getMethod('size');
var_dump($size->getReturnType()->getName());

$grow = $ref->getMethod('grow');
var_dump($grow->getReturnType()->getName());
var_dump($grow->getNumberOfRequiredParameters());
?>
--EXPECTF--
int(10)
bool(true)
int(42)
NULL
bool(true)
int(99)
NULL
string(25) "Table index out of bounds"
set out of bounds: caught
string(25) "Table index out of bounds"
int(10)
int(15)
string(5) "mixed"
int(1)
string(4) "void"
int(2)
string(3) "int"
string(3) "int"
int(2)
