--TEST--
Reentrant execution: WASM calls host which calls back into WASM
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

$engine = new Engine();
$linker = new Linker($engine);

// The host function calls back into WASM to compute fibonacci
$linker->defineFunc("env", "callback",
    new FuncType([ValType::I32], [ValType::I32]),
    function (Caller $caller, int $n): int {
        if ($n <= 1) return 1;
        $fib = $caller->getExport("fib");
        return $fib->call($n - 1) + $fib->call($n - 2);
    }
);

$module = Module::fromWat($engine, '(module
    (import "env" "callback" (func $cb (param i32) (result i32)))
    (func (export "fib") (param i32) (result i32)
        local.get 0
        call $cb)
)');

$store = new Store($engine);
$instance = $linker->instantiate($store, $module);
var_dump($instance->getFunc("fib")->call(10));
?>
--EXPECT--
int(89)
