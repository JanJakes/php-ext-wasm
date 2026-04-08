--TEST--
Host function with multiple return values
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

$engine = new Engine();
$linker = new Linker($engine);

$linker->defineFunc("env", "swap",
    new FuncType(
        [ValType::I32, ValType::I64],
        [ValType::I64, ValType::I32]
    ),
    function (int $a, int $b): array {
        return [$b, $a];
    }
);

$module = Module::fromWat($engine, '(module
    (import "env" "swap" (func $swap (param i32 i64) (result i64 i32)))
    (func (export "test") (result i64 i32)
        i32.const 42
        i64.const 100
        call $swap)
)');

$store = new Store($engine);
$instance = $linker->instantiate($store, $module);
$result = $instance->getFunc("test")->call();
var_dump($result);
?>
--EXPECT--
array(2) {
  [0]=>
  int(100)
  [1]=>
  int(42)
}
