--TEST--
Wasm\OptLevel enum
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\OptLevel;

// Verify it is an int-backed enum
$ref = new ReflectionEnum(OptLevel::class);
var_dump($ref->isBacked());
var_dump($ref->getBackingType()->getName());

// Verify all cases and their values
$expected = [
    'None' => 0,
    'Speed' => 1,
    'SpeedAndSize' => 2,
];

$cases = OptLevel::cases();
var_dump(count($cases) === count($expected));

foreach ($expected as $name => $value) {
    $case = constant("Wasm\\OptLevel::$name");
    var_dump($case->name === $name);
    var_dump($case->value === $value);
}

// Verify from() works
var_dump(OptLevel::from(0) === OptLevel::None);
var_dump(OptLevel::from(2) === OptLevel::SpeedAndSize);

// Verify tryFrom() returns null for invalid values
var_dump(OptLevel::tryFrom(99));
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
NULL
