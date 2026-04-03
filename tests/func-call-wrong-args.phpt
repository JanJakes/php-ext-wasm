--TEST--
Wasm\Func::call() error handling for wrong arguments
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\Engine;
use Wasm\Module;
use Wasm\Store;
use Wasm\Linker;

$engine = new Engine();
$module = Module::fromWat($engine, '(module
    (func (export "add") (param i32 i32) (result i32)
        local.get 0
        local.get 1
        i32.add)
    (func (export "nop"))
)');

$store = new Store($engine);
$linker = new Linker($engine);
$instance = $linker->instantiate($store, $module);

$add = $instance->getFunc("add");
$nop = $instance->getFunc("nop");

// Too few arguments
try {
    $add->call(1);
    echo "ERROR: should have thrown\n";
} catch (\ArgumentCountError $e) {
    echo "ArgumentCountError: " . $e->getMessage() . "\n";
}

// Too many arguments
try {
    $add->call(1, 2, 3);
    echo "ERROR: should have thrown\n";
} catch (\ArgumentCountError $e) {
    echo "ArgumentCountError: " . $e->getMessage() . "\n";
}

// Arguments to a no-param function
try {
    $nop->call(1);
    echo "ERROR: should have thrown\n";
} catch (\ArgumentCountError $e) {
    echo "ArgumentCountError: " . $e->getMessage() . "\n";
}

// i32 out-of-range value
try {
    $add->call(3000000000, 0);
    echo "ERROR: should have thrown\n";
} catch (\ValueError $e) {
    echo "ValueError: " . $e->getMessage() . "\n";
}
?>
--EXPECT--
ArgumentCountError: Wasm function expects 2 argument(s), 1 given
ArgumentCountError: Wasm function expects 2 argument(s), 3 given
ArgumentCountError: Wasm function expects 0 argument(s), 1 given
ValueError: Value 3000000000 is out of range for i32
