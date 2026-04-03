--TEST--
Epoch interruption throws ResourceLimitException with Interrupt trap code
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\Config;
use Wasm\Engine;
use Wasm\Module;
use Wasm\Store;
use Wasm\Linker;
use Wasm\ResourceLimitException;
use Wasm\TrapCode;

$config = new Config();
$config->setEpochInterruption(true);
$engine = new Engine($config);

// Simple function that runs a counter loop
$module = Module::fromWat($engine, '(module
    (func (export "work") (result i32)
        (local $i i32)
        (local.set $i (i32.const 0))
        (loop $loop
            (local.set $i (i32.add (local.get $i) (i32.const 1)))
            (br $loop))
        (local.get $i))
)');

$store = new Store($engine);
// Deadline of 1 tick beyond current epoch
$store->setEpochDeadline(1);

// Increment epoch past the deadline before calling
$engine->incrementEpoch();

$linker = new Linker($engine);
$instance = $linker->instantiate($store, $module);

try {
    $instance->getFunc("work")->call();
    echo "ERROR: should have trapped\n";
} catch (ResourceLimitException $e) {
    echo "caught ResourceLimitException\n";
    var_dump($e->getTrapCode() === TrapCode::Interrupt);
}
?>
--EXPECT--
caught ResourceLimitException
bool(true)
