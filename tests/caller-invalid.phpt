--TEST--
Wasm\Caller throws when used outside its host function
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\Engine;
use Wasm\Module;
use Wasm\Store;
use Wasm\Linker;
use Wasm\FuncType;
use Wasm\ValType;
use Wasm\Caller;
use Wasm\Exception;

$engine = new Engine();
$linker = new Linker($engine);

// Capture the Caller object to use after the callback returns
$capturedCaller = null;

$linker->defineFunc("env", "capture", new FuncType([], [ValType::I32]),
    function (Caller $caller) use (&$capturedCaller): int {
        $capturedCaller = $caller;
        // Caller is valid inside the callback
        $mem = $caller->getExport("memory");
        return ($mem !== null) ? 1 : 0;
    });

$module = Module::fromWat($engine, '(module
    (import "env" "capture" (func $capture (result i32)))
    (memory (export "memory") 1)
    (func (export "test") (result i32)
        call $capture)
)');

$store = new Store($engine);
$instance = $linker->instantiate($store, $module);

// The captured caller is valid during the call
var_dump($instance->getFunc("test")->call());

// After the call, the Caller should be invalidated
var_dump($capturedCaller instanceof Caller);

try {
    $capturedCaller->getExport("memory");
    echo "ERROR: should have thrown\n";
} catch (Exception $e) {
    var_dump(str_contains($e->getMessage(), "no longer valid"));
}

echo "done\n";
?>
--EXPECT--
int(1)
bool(true)
bool(true)
done
