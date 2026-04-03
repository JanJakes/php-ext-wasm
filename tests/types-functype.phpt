--TEST--
Wasm\FuncType construction and accessors
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\FuncType;
use Wasm\ValType;

// Empty params and results
$ft = new FuncType([], []);
var_dump($ft->getParams());
var_dump($ft->getResults());

// Params only
$ft = new FuncType([ValType::I32, ValType::I64], []);
$params = $ft->getParams();
var_dump(count($params));
var_dump($params[0] === ValType::I32);
var_dump($params[1] === ValType::I64);
var_dump($ft->getResults());

// Results only
$ft = new FuncType([], [ValType::F32]);
var_dump($ft->getParams());
$results = $ft->getResults();
var_dump(count($results));
var_dump($results[0] === ValType::F32);

// Both params and results
$ft = new FuncType(
    [ValType::I32, ValType::F64],
    [ValType::I64, ValType::F32]
);
$params = $ft->getParams();
$results = $ft->getResults();
var_dump(count($params));
var_dump($params[0] === ValType::I32);
var_dump($params[1] === ValType::F64);
var_dump(count($results));
var_dump($results[0] === ValType::I64);
var_dump($results[1] === ValType::F32);

// All value types
$ft = new FuncType(
    [ValType::I32, ValType::I64, ValType::F32, ValType::F64, ValType::FuncRef, ValType::ExternRef],
    []
);
$params = $ft->getParams();
var_dump(count($params));
var_dump($params[0] === ValType::I32);
var_dump($params[1] === ValType::I64);
var_dump($params[2] === ValType::F32);
var_dump($params[3] === ValType::F64);
var_dump($params[4] === ValType::FuncRef);
var_dump($params[5] === ValType::ExternRef);

// Class is final
$ref = new ReflectionClass(FuncType::class);
var_dump($ref->isFinal());

// Not cloneable
try {
    $ft = new FuncType([], []);
    clone $ft;
    echo "ERROR: should not be cloneable\n";
} catch (\Error $e) {
    var_dump(str_contains($e->getMessage(), 'uncloneable'));
}

// Not serializable
try {
    serialize(new FuncType([], []));
    echo "ERROR: should not be serializable\n";
} catch (\Exception $e) {
    var_dump(str_contains($e->getMessage(), 'Serialization'));
}
?>
--EXPECT--
array(0) {
}
array(0) {
}
int(2)
bool(true)
bool(true)
array(0) {
}
array(0) {
}
int(1)
bool(true)
int(2)
bool(true)
bool(true)
int(2)
bool(true)
bool(true)
int(6)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
