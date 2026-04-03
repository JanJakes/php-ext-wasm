--TEST--
Wasm\Instance export getters
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\Engine;
use Wasm\Module;
use Wasm\Store;
use Wasm\Linker;
use Wasm\Instance;

$engine = new Engine();
$module = Module::fromWat($engine, '(module
    (func (export "add") (param i32 i32) (result i32)
        local.get 0
        local.get 1
        i32.add)
    (memory (export "mem") 1 4)
    (table (export "tbl") 1 funcref)
    (global (export "g") i32 i32.const 99)
)');

$store = new Store($engine);
$linker = new Linker($engine);
$instance = $linker->instantiate($store, $module);

// Class is final
$ref = new ReflectionClass(Instance::class);
var_dump($ref->isFinal());

// Not cloneable
try {
    clone $instance;
    echo "ERROR: should not be cloneable\n";
} catch (\Error $e) {
    var_dump(str_contains($e->getMessage(), 'uncloneable'));
}

// getFunc returns Func for an exported function
$func = $instance->getFunc("add");
var_dump($func instanceof \Wasm\Func);

// getMemory returns Memory for an exported memory
$memory = $instance->getMemory("mem");
var_dump($memory instanceof \Wasm\Memory);

// getTable returns Table for an exported table
$table = $instance->getTable("tbl");
var_dump($table instanceof \Wasm\Table);

// getGlobal returns Global_ for an exported global
$global = $instance->getGlobal("g");
var_dump($global instanceof \Wasm\Global_);

// Non-existent export returns null
var_dump($instance->getFunc("nonexistent"));
var_dump($instance->getMemory("nonexistent"));
var_dump($instance->getTable("nonexistent"));
var_dump($instance->getGlobal("nonexistent"));

// Wrong kind returns null (e.g., getFunc on a memory export)
var_dump($instance->getFunc("mem"));
var_dump($instance->getMemory("add"));

// Return type signatures (nullable)
$getFunc = $ref->getMethod('getFunc');
var_dump($getFunc->getReturnType()->allowsNull());
var_dump($getFunc->getReturnType()->getName());
var_dump($getFunc->getNumberOfRequiredParameters());

$getMemory = $ref->getMethod('getMemory');
var_dump($getMemory->getReturnType()->allowsNull());
var_dump($getMemory->getReturnType()->getName());

$getTable = $ref->getMethod('getTable');
var_dump($getTable->getReturnType()->allowsNull());
var_dump($getTable->getReturnType()->getName());

$getGlobal = $ref->getMethod('getGlobal');
var_dump($getGlobal->getReturnType()->allowsNull());
var_dump($getGlobal->getReturnType()->getName());

// Export class reflection
foreach (['Wasm\Func', 'Wasm\Memory', 'Wasm\Table', 'Wasm\Global_'] as $class) {
    $r = new ReflectionClass($class);
    echo $r->getShortName() . ': final=' . ($r->isFinal() ? 'yes' : 'no') . "\n";
}
?>
--EXPECT--
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
NULL
NULL
NULL
NULL
NULL
NULL
bool(true)
string(9) "Wasm\Func"
int(1)
bool(true)
string(11) "Wasm\Memory"
bool(true)
string(10) "Wasm\Table"
bool(true)
string(12) "Wasm\Global_"
Func: final=yes
Memory: final=yes
Table: final=yes
Global_: final=yes
