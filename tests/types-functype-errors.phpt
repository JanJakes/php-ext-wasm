--TEST--
Wasm\FuncType error handling
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\FuncType;
use Wasm\ValType;

// Non-ValType element in params
try {
    new FuncType(["not a valtype"], []);
} catch (\TypeError $e) {
    echo $e->getMessage() . "\n";
}

// Non-ValType element in results
try {
    new FuncType([], [42]);
} catch (\TypeError $e) {
    echo $e->getMessage() . "\n";
}

// Mixed valid and invalid in params
try {
    new FuncType([ValType::I32, "bad"], []);
} catch (\TypeError $e) {
    echo $e->getMessage() . "\n";
}

// Object that is not ValType
try {
    new FuncType([new \stdClass()], []);
} catch (\TypeError $e) {
    echo $e->getMessage() . "\n";
}

// Wrong argument types (not arrays)
try {
    new FuncType("not an array", []);
} catch (\TypeError $e) {
    echo "params not array: caught TypeError\n";
}

try {
    new FuncType([], 123);
} catch (\TypeError $e) {
    echo "results not array: caught TypeError\n";
}

// Too few arguments
try {
    new FuncType([]);
} catch (\ArgumentCountError $e) {
    echo "too few args: caught ArgumentCountError\n";
}
?>
--EXPECT--
Wasm\FuncType::__construct(): Argument #1 ($params) must contain only Wasm\ValType cases
Wasm\FuncType::__construct(): Argument #2 ($results) must contain only Wasm\ValType cases
Wasm\FuncType::__construct(): Argument #1 ($params) must contain only Wasm\ValType cases
Wasm\FuncType::__construct(): Argument #1 ($params) must contain only Wasm\ValType cases
params not array: caught TypeError
results not array: caught TypeError
too few args: caught ArgumentCountError
