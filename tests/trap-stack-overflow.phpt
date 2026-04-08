--TEST--
TrapException with TrapCode::StackOverflow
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
$module = Module::fromWat($engine, '(module (func $r (export "recurse") (call $r)))');
$store = new Store($engine);
$linker = new Linker($engine);
$instance = $linker->instantiate($store, $module);

try {
    $instance->getFunc("recurse")->call();
    echo "ERROR: should have trapped\n";
} catch (TrapException $e) {
    var_dump($e->getTrapCode() === TrapCode::StackOverflow);
    var_dump(count($e->getWasmTrace()) > 0);
}
?>
--EXPECT--
bool(true)
bool(true)
