--TEST--
Fuel exhaustion throws ResourceLimitException with OutOfFuel trap code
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
$config->setConsumeFuel(true);
$engine = new Engine($config);

// Infinite loop module
$module = Module::fromWat($engine, '(module
    (func (export "loop") (loop br 0))
)');

$store = new Store($engine);
$store->setFuel(1000);

$linker = new Linker($engine);
$instance = $linker->instantiate($store, $module);

try {
    $instance->getFunc("loop")->call();
    echo "ERROR: should have trapped\n";
} catch (ResourceLimitException $e) {
    echo "caught ResourceLimitException\n";
    var_dump($e->getTrapCode() === TrapCode::OutOfFuel);

    // Fuel should be exhausted
    var_dump($store->getFuel());
}

// Verify fuel is consumed by normal execution
$module2 = Module::fromWat($engine, '(module
    (func (export "add") (param i32 i32) (result i32)
        local.get 0
        local.get 1
        i32.add)
)');

$store2 = new Store($engine);
$store2->setFuel(10000);
$instance2 = $linker->instantiate($store2, $module2);
$instance2->getFunc("add")->call(1, 2);
$remaining = $store2->getFuel();
echo "fuel consumed: " . ($remaining < 10000 ? "yes" : "no") . "\n";
?>
--EXPECT--
caught ResourceLimitException
bool(true)
int(0)
fuel consumed: yes
