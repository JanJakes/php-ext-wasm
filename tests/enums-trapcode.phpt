--TEST--
Wasm\TrapCode enum
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\TrapCode;

// Verify it is an int-backed enum
$ref = new ReflectionEnum(TrapCode::class);
var_dump($ref->isBacked());
var_dump($ref->getBackingType()->getName());

// Verify all cases and their values
$expected = [
    'StackOverflow' => 0,
    'MemoryOutOfBounds' => 1,
    'HeapMisaligned' => 2,
    'TableOutOfBounds' => 3,
    'IndirectCallToNull' => 4,
    'BadSignature' => 5,
    'IntegerOverflow' => 6,
    'IntegerDivisionByZero' => 7,
    'BadConversionToInteger' => 8,
    'UnreachableCodeReached' => 9,
    'Interrupt' => 10,
    'AlwaysTrapAdapter' => 11,
    'OutOfFuel' => 12,
    'GuestPanic' => 13,
];

$cases = TrapCode::cases();
var_dump(count($cases) === count($expected));

foreach ($expected as $name => $value) {
    $case = constant("Wasm\\TrapCode::$name");
    var_dump($case->name === $name);
    var_dump($case->value === $value);
}

// Verify from() works
var_dump(TrapCode::from(0) === TrapCode::StackOverflow);
var_dump(TrapCode::from(13) === TrapCode::GuestPanic);

// Verify tryFrom() returns null for invalid values
var_dump(TrapCode::tryFrom(99));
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
bool(true)
NULL
