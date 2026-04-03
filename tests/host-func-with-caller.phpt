--TEST--
Host function with Wasm\Caller parameter to access exports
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
use Wasm\Memory;

$engine = new Engine();
$linker = new Linker($engine);

// Host function that reads from wasm memory via Caller
$linker->defineFunc("env", "read_byte", new FuncType([ValType::I32], [ValType::I32]),
    function (Caller $caller, int $offset): int {
        $mem = $caller->getExport("memory");
        if (!($mem instanceof Memory)) {
            throw new \RuntimeException("memory export not found");
        }
        return ord($mem->read($offset, 1));
    });

// Host function that writes to wasm memory via Caller
$linker->defineFunc("env", "write_byte", new FuncType([ValType::I32, ValType::I32], []),
    function (Caller $caller, int $offset, int $value): void {
        $mem = $caller->getExport("memory");
        if (!($mem instanceof Memory)) {
            throw new \RuntimeException("memory export not found");
        }
        $mem->write($offset, chr($value));
    });

$module = Module::fromWat($engine, '(module
    (import "env" "read_byte" (func $read_byte (param i32) (result i32)))
    (import "env" "write_byte" (func $write_byte (param i32 i32)))
    (memory (export "memory") 1)

    ;; Store value 42 at offset 0, then read it back
    (func (export "test_roundtrip") (result i32)
        i32.const 0
        i32.const 42
        call $write_byte
        i32.const 0
        call $read_byte)

    ;; Initialize memory with data, then read it
    (data (i32.const 100) "Hello")
    (func (export "read_at_100") (result i32)
        i32.const 100
        call $read_byte)
)');

$store = new Store($engine);
$instance = $linker->instantiate($store, $module);

// Test roundtrip: write then read
var_dump($instance->getFunc("test_roundtrip")->call());

// Test reading pre-initialized data ('H' = 72)
var_dump($instance->getFunc("read_at_100")->call());

// Caller class reflection
$ref = new ReflectionClass(Caller::class);
var_dump($ref->isFinal());

// getExport method exists
$getExport = $ref->getMethod('getExport');
var_dump($getExport->getNumberOfRequiredParameters());

// Caller is not user-constructable (no public constructor)
// It can only be obtained as a parameter to a host function callback
echo "Caller class: ok\n";

// Verify non-existent export returns null
$linker2 = new Linker($engine);
$gotNull = false;
$linker2->defineFunc("env", "check_null", new FuncType([], [ValType::I32]),
    function (Caller $caller) use (&$gotNull): int {
        $result = $caller->getExport("nonexistent");
        $gotNull = ($result === null);
        return $gotNull ? 1 : 0;
    });

$module2 = Module::fromWat($engine, '(module
    (import "env" "check_null" (func $check (result i32)))
    (memory (export "memory") 1)
    (func (export "test") (result i32)
        call $check)
)');

$store2 = new Store($engine);
$instance2 = $linker2->instantiate($store2, $module2);
var_dump($instance2->getFunc("test")->call());
var_dump($gotNull);
?>
--EXPECT--
int(42)
int(72)
bool(true)
int(1)
Caller class: ok
int(1)
bool(true)
