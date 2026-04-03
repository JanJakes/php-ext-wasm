--TEST--
PHP exception in host function becomes WASM trap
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
use Wasm\TrapException;

$engine = new Engine();
$linker = new Linker($engine);

// Host function that throws a PHP exception
$linker->defineFunc("env", "fail", new FuncType([ValType::I32], [ValType::I32]),
    function (int $x): int {
        throw new \RuntimeException("Something went wrong in PHP: $x");
    });

$module = Module::fromWat($engine, '(module
    (import "env" "fail" (func $fail (param i32) (result i32)))
    (func (export "test") (param i32) (result i32)
        local.get 0
        call $fail)
)');

$store = new Store($engine);
$instance = $linker->instantiate($store, $module);

try {
    $instance->getFunc("test")->call(42);
    echo "ERROR: should have thrown\n";
} catch (TrapException $e) {
    var_dump(str_contains($e->getMessage(), "Something went wrong in PHP: 42"));
}

// Verify we can still call functions after a trap
$linker2 = new Linker($engine);
$callCount = 0;
$linker2->defineFunc("env", "maybe_fail", new FuncType([ValType::I32], [ValType::I32]),
    function (int $x) use (&$callCount): int {
        $callCount++;
        if ($x == 0) {
            throw new \RuntimeException("fail on zero");
        }
        return $x * 2;
    });

$module2 = Module::fromWat($engine, '(module
    (import "env" "maybe_fail" (func $mf (param i32) (result i32)))
    (func (export "test") (param i32) (result i32)
        local.get 0
        call $mf)
)');

$store2 = new Store($engine);
$instance2 = $linker2->instantiate($store2, $module2);
$fn = $instance2->getFunc("test");

// Should succeed
var_dump($fn->call(5));

// Should trap
try {
    $fn->call(0);
} catch (TrapException $e) {
    var_dump(str_contains($e->getMessage(), "fail on zero"));
}

// Should succeed again
var_dump($fn->call(3));
var_dump($callCount);
?>
--EXPECT--
bool(true)
int(10)
bool(true)
int(6)
int(3)
