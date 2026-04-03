--TEST--
Wasm\Store fuel management
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\Store;
use Wasm\Engine;
use Wasm\Config;
use Wasm\Exception;

// Fuel requires Config with consumeFuel enabled
$config = new Config();
$config->setConsumeFuel(true);
$engine = new Engine($config);
$store = new Store($engine);

// Set and get fuel
$store->setFuel(1000);
var_dump($store->getFuel());

// Set fuel to zero
$store->setFuel(0);
var_dump($store->getFuel());

// Set a large fuel value
$store->setFuel(999999);
var_dump($store->getFuel());

// Fuel not enabled throws exception
$engine2 = new Engine();
$store2 = new Store($engine2);

try {
    $store2->setFuel(100);
    echo "ERROR: should have thrown\n";
} catch (Exception $e) {
    echo "setFuel without config: caught exception\n";
}

try {
    $store2->getFuel();
    echo "ERROR: should have thrown\n";
} catch (Exception $e) {
    echo "getFuel without config: caught exception\n";
}
?>
--EXPECT--
int(1000)
int(0)
int(999999)
setFuel without config: caught exception
getFuel without config: caught exception
