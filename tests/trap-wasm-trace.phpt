--TEST--
TrapException getWasmTrace() returns FrameInfo objects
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
use Wasm\FrameInfo;

$engine = new Engine();
$module = Module::fromWat($engine, '(module
    (func $inner unreachable)
    (func (export "outer") call $inner)
)');

$store = new Store($engine);
$linker = new Linker($engine);
$instance = $linker->instantiate($store, $module);

try {
    $instance->getFunc("outer")->call();
    echo "ERROR: should have trapped\n";
} catch (TrapException $e) {
    var_dump($e->getTrapCode() === TrapCode::UnreachableCodeReached);

    $trace = $e->getWasmTrace();
    var_dump(is_array($trace));
    var_dump(count($trace) >= 2);

    // First frame is the innermost ($inner, func index 0)
    $frame0 = $trace[0];
    var_dump($frame0 instanceof FrameInfo);
    var_dump($frame0->getFuncIndex());
    var_dump($frame0->getFuncName());

    // Second frame is the caller (outer, func index 1)
    $frame1 = $trace[1];
    var_dump($frame1 instanceof FrameInfo);
    var_dump($frame1->getFuncIndex());

    // Module offset is a non-negative integer
    var_dump($frame0->getModuleOffset() >= 0);
}
?>
--EXPECT--
bool(true)
bool(true)
bool(true)
bool(true)
int(0)
string(5) "inner"
bool(true)
int(1)
bool(true)
