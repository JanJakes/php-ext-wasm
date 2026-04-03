--TEST--
Wasm\Engine config consumed state
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\Engine;
use Wasm\Config;
use Wasm\Exception;

// Passing same config twice throws
$config = new Config();
$engine1 = new Engine($config);
echo "first engine: ok\n";

try {
    $engine2 = new Engine($config);
    echo "ERROR: should have thrown\n";
} catch (Exception $e) {
    var_dump($e->getMessage());
}

// Consumed config also rejects setters
try {
    $config->setConsumeFuel(true);
    echo "ERROR: setter should have thrown\n";
} catch (Exception $e) {
    var_dump($e->getMessage());
}
?>
--EXPECT--
first engine: ok
string(45) "Config has already been consumed by an Engine"
string(45) "Config has already been consumed by an Engine"
