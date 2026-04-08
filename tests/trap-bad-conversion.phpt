--TEST--
TrapException with TrapCode::BadConversionToInteger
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
    (func (export "nan_to_int") (result i32)
        f64.const nan
        i32.trunc_f64_s)
)');
$store = new Store($engine);
$linker = new Linker($engine);
$instance = $linker->instantiate($store, $module);

try {
    $instance->getFunc("nan_to_int")->call();
    echo "ERROR: should have trapped\n";
} catch (TrapException $e) {
    var_dump($e->getTrapCode() === TrapCode::BadConversionToInteger);
}
?>
--EXPECT--
bool(true)
