--TEST--
Wasm\ValType enum
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\ValType;

// Verify it is an int-backed enum
$ref = new ReflectionEnum(ValType::class);
var_dump($ref->isBacked());
var_dump($ref->getBackingType()->getName());

// Verify all cases and their values
$expected = [
    'I32' => 0,
    'I64' => 1,
    'F32' => 2,
    'F64' => 3,
    'FuncRef' => 4,
    'ExternRef' => 5,
];

$cases = ValType::cases();
var_dump(count($cases) === count($expected));

foreach ($expected as $name => $value) {
    $case = constant("Wasm\\ValType::$name");
    var_dump($case->name === $name);
    var_dump($case->value === $value);
}

// Verify from() works
var_dump(ValType::from(0) === ValType::I32);
var_dump(ValType::from(5) === ValType::ExternRef);

// Verify tryFrom() returns null for invalid values
var_dump(ValType::tryFrom(99));
?>
--EXPECT--
bool(true)
string(3) "int"
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
NULL
