--TEST--
TrapException with TrapCode::IntegerDivisionByZero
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
    (func (export "div_zero") (param i32 i32) (result i32)
        local.get 0
        local.get 1
        i32.div_s)
)');

$store = new Store($engine);
$linker = new Linker($engine);
$instance = $linker->instantiate($store, $module);

try {
    $instance->getFunc("div_zero")->call(42, 0);
    echo "ERROR: should have trapped\n";
} catch (TrapException $e) {
    echo "caught TrapException\n";
    var_dump($e->getTrapCode() === TrapCode::IntegerDivisionByZero);
}
?>
--EXPECT--
caught TrapException
bool(true)
