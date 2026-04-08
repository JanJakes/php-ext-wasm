--TEST--
Using Store and Module from different Engines does not crash
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\Engine;
use Wasm\Module;
use Wasm\Store;
use Wasm\Linker;
use Wasm\Exception;

$engine1 = new Engine();
$engine2 = new Engine();
$module = Module::fromWat($engine1, '(module (func (export "f")))');
$store = new Store($engine2);
$linker = new Linker($engine2);

try {
    $linker->instantiate($store, $module);
    echo "no error\n";
} catch (Exception $e) {
    echo "caught\n";
}
?>
--EXPECTF--
%s
