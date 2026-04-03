--TEST--
TrapException with TrapCode::MemoryOutOfBounds
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\Engine;
use Wasm\Module;
use Wasm\Store;
use Wasm\Linker;
use Wasm\TrapException;
use Wasm\TrapCode;

$engine = new Engine();
// Load from address far beyond 1-page memory (65536 bytes)
$module = Module::fromWat($engine, '(module
    (memory (export "mem") 1)
    (func (export "oob") (result i32)
        i32.const 1000000
        i32.load)
)');

$store = new Store($engine);
$linker = new Linker($engine);
$instance = $linker->instantiate($store, $module);

try {
    $instance->getFunc("oob")->call();
    echo "ERROR: should have trapped\n";
} catch (TrapException $e) {
    echo "caught TrapException\n";
    var_dump($e->getTrapCode() === TrapCode::MemoryOutOfBounds);
}
?>
--EXPECT--
caught TrapException
bool(true)
