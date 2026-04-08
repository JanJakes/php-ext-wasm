--TEST--
TrapException with TrapCode::IntegerOverflow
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
$module = Module::fromWat($engine, '(module
    (func (export "overflow") (result i32)
        f64.const 1e100
        i32.trunc_f64_s)
)');
$store = new Store($engine);
$linker = new Linker($engine);
$instance = $linker->instantiate($store, $module);

try {
    $instance->getFunc("overflow")->call();
    echo "ERROR: should have trapped\n";
} catch (TrapException $e) {
    var_dump($e->getTrapCode() === TrapCode::IntegerOverflow);
}
?>
--EXPECT--
bool(true)
