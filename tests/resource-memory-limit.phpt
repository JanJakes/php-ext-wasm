--TEST--
Memory limit via setLimits prevents memory.grow beyond limit
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\Engine;
use Wasm\Module;
use Wasm\Store;
use Wasm\Linker;

$engine = new Engine();

// Module that tries to grow memory by 10 pages (640KB)
$module = Module::fromWat($engine, '(module
    (memory (export "mem") 1)
    (func (export "grow") (result i32)
        i32.const 10
        memory.grow)
)');

$store = new Store($engine);
// Limit memory to 1 page (65536 bytes) - cannot grow beyond this
$store->setLimits(memory: 65536);

$linker = new Linker($engine);
$instance = $linker->instantiate($store, $module);

// memory.grow returns -1 on failure
$result = $instance->getFunc("grow")->call();
var_dump($result);

// Verify it works without limit
$store2 = new Store($engine);
$instance2 = $linker->instantiate($store2, $module);
$result2 = $instance2->getFunc("grow")->call();
// Should return old page count (1) on success
var_dump($result2);
?>
--EXPECT--
int(-1)
int(1)
