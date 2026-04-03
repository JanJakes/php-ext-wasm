--TEST--
Wasm\Store setLimits
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\Store;
use Wasm\Engine;

$engine = new Engine();
$store = new Store($engine);

// setLimits with no arguments (all defaults)
$store->setLimits();
echo "no args: ok\n";

// setLimits with all arguments
$store->setLimits(
    memory: 1048576,
    tableElements: 100,
    instances: 10,
    tables: 5,
    memories: 3,
);
echo "all args: ok\n";

// setLimits with partial arguments
$store->setLimits(memory: 2097152);
echo "memory only: ok\n";

$store->setLimits(instances: 50, tables: 20);
echo "instances and tables: ok\n";

// setLimits with null (explicit unlimited)
$store->setLimits(memory: null, tableElements: 500);
echo "null memory: ok\n";

// setLimits with positional arguments
$store->setLimits(4096, 200, 5, 5, 2);
echo "positional args: ok\n";
?>
--EXPECT--
no args: ok
all args: ok
memory only: ok
instances and tables: ok
null memory: ok
positional args: ok
