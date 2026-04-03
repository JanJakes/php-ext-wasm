--TEST--
Wasm\Memory out of bounds access throws exceptions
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
$module = Module::fromWat($engine, '(module (memory (export "memory") 1))');
$store = new Store($engine);
$linker = new Linker($engine);
$instance = $linker->instantiate($store, $module);
$mem = $instance->getMemory("memory");

// 1 page = 65536 bytes

// read: negative offset
try {
    $mem->read(-1, 1);
    echo "ERROR\n";
} catch (Exception $e) {
    var_dump($e->getMessage());
}

// read: past end
try {
    $mem->read(65535, 2);
    echo "ERROR\n";
} catch (Exception $e) {
    var_dump($e->getMessage());
}

// read: negative length
try {
    $mem->read(0, -1);
    echo "ERROR\n";
} catch (Exception $e) {
    var_dump($e->getMessage());
}

// write: negative offset
try {
    $mem->write(-1, "x");
    echo "ERROR\n";
} catch (Exception $e) {
    var_dump($e->getMessage());
}

// write: past end
try {
    $mem->write(65536, "x");
    echo "ERROR\n";
} catch (Exception $e) {
    var_dump($e->getMessage());
}

// readI32: negative offset
try {
    $mem->readI32(-1);
    echo "ERROR\n";
} catch (Exception $e) {
    var_dump($e->getMessage());
}

// readI32: not enough room
try {
    $mem->readI32(65534);
    echo "ERROR\n";
} catch (Exception $e) {
    var_dump($e->getMessage());
}

// writeI64: past end
try {
    $mem->writeI64(65530, 0);
    echo "ERROR\n";
} catch (Exception $e) {
    var_dump($e->getMessage());
}

// readF32: past end
try {
    $mem->readF32(65534);
    echo "ERROR\n";
} catch (Exception $e) {
    var_dump($e->getMessage());
}

// readF64: past end
try {
    $mem->readF64(65530);
    echo "ERROR\n";
} catch (Exception $e) {
    var_dump($e->getMessage());
}

// Boundary: reading exactly at the last valid offset succeeds
$mem->writeI32(65532, 99);
var_dump($mem->readI32(65532));

// Boundary: one byte past fails
try {
    $mem->readI32(65533);
    echo "ERROR\n";
} catch (Exception $e) {
    var_dump($e->getMessage());
}

echo "done\n";
?>
--EXPECT--
string(27) "Memory access out of bounds"
string(27) "Memory access out of bounds"
string(27) "Memory access out of bounds"
string(27) "Memory access out of bounds"
string(27) "Memory access out of bounds"
string(27) "Memory access out of bounds"
string(27) "Memory access out of bounds"
string(27) "Memory access out of bounds"
string(27) "Memory access out of bounds"
string(27) "Memory access out of bounds"
int(99)
string(27) "Memory access out of bounds"
done
