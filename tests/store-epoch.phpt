--TEST--
Wasm\Store setEpochDeadline
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\Store;
use Wasm\Engine;
use Wasm\Config;

// Epoch deadline requires Config with epochInterruption enabled
$config = new Config();
$config->setEpochInterruption(true);
$engine = new Engine($config);
$store = new Store($engine);

// setEpochDeadline does not throw
$store->setEpochDeadline(1);
echo "deadline 1: ok\n";

$store->setEpochDeadline(100);
echo "deadline 100: ok\n";

// Works without epoch interruption too (just sets the value)
$store2 = new Store(new Engine());
$store2->setEpochDeadline(5);
echo "no epoch config: ok\n";
?>
--EXPECT--
deadline 1: ok
deadline 100: ok
no epoch config: ok
