--TEST--
Caller::getExport accessing Global export from host function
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
use Wasm\Global_;

$engine = new Engine();
$linker = new Linker($engine);

$linker->defineFunc("env", "read_global",
    new FuncType([], [ValType::I32]),
    function (Caller $caller): int {
        $g = $caller->getExport("g");
        return $g->get();
    }
);

$module = Module::fromWat($engine, '(module
    (import "env" "read_global" (func $rg (result i32)))
    (global (export "g") (mut i32) (i32.const 99))
    (func (export "test") (result i32) call $rg)
)');

$store = new Store($engine);
$instance = $linker->instantiate($store, $module);
var_dump($instance->getFunc("test")->call());
?>
--EXPECT--
int(99)
