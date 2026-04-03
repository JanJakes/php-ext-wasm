--TEST--
Wasm\Memory::size() and grow()
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\Engine;
use Wasm\Module;
use Wasm\Store;
use Wasm\Linker;
use Wasm\Exception;

$engine = new Engine();
$module = Module::fromWat($engine, '(module (memory (export "memory") 1 4))');
$store = new Store($engine);
$linker = new Linker($engine);
$instance = $linker->instantiate($store, $module);
$mem = $instance->getMemory("memory");

// Initial size: 1 page = 65536 bytes
var_dump($mem->size());

// Grow by 1 page, returns previous page count
$prev = $mem->grow(1);
var_dump($prev);

// Size now 2 pages
var_dump($mem->size());

// Grow by 0 is valid
$prev = $mem->grow(0);
var_dump($prev);

// Grow by 2 more pages (to max of 4)
$prev = $mem->grow(2);
var_dump($prev);
var_dump($mem->size());

// Growing beyond max fails
try {
    $mem->grow(1);
    echo "ERROR: should have thrown\n";
} catch (Exception $e) {
    echo "grow beyond max threw exception\n";
}

// Data persists after grow
$engine2 = new Engine();
$module2 = Module::fromWat($engine2, '(module (memory (export "memory") 1))');
$store2 = new Store($engine2);
$linker2 = new Linker($engine2);
$instance2 = $linker2->instantiate($store2, $module2);
$mem2 = $instance2->getMemory("memory");

$mem2->write(100, "persist");
$mem2->grow(1);
var_dump($mem2->read(100, 7));

// Can write to newly grown pages
$mem2->write(65536, "new page");
var_dump($mem2->read(65536, 8));

// Negative delta throws
try {
    $mem2->grow(-1);
    echo "ERROR\n";
} catch (Exception $e) {
    var_dump($e->getMessage());
}
?>
--EXPECT--
int(65536)
int(1)
int(131072)
int(2)
int(2)
int(262144)
grow beyond max threw exception
string(7) "persist"
string(8) "new page"
string(32) "Delta pages must not be negative"
