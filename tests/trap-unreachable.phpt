--TEST--
TrapException with TrapCode::UnreachableCodeReached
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
    (func (export "trap") unreachable)
)');

$store = new Store($engine);
$linker = new Linker($engine);
$instance = $linker->instantiate($store, $module);

try {
    $instance->getFunc("trap")->call();
    echo "ERROR: should have trapped\n";
} catch (TrapException $e) {
    echo "caught TrapException\n";
    var_dump($e->getTrapCode() === TrapCode::UnreachableCodeReached);
    var_dump(str_contains($e->getMessage(), 'unreachable'));
}
?>
--EXPECT--
caught TrapException
bool(true)
bool(true)
