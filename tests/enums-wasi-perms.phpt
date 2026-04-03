--TEST--
Wasm\WasiDirPerms and Wasm\WasiFilePerms enums
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\WasiDirPerms;
use Wasm\WasiFilePerms;

// --- WasiDirPerms ---
$ref = new ReflectionEnum(WasiDirPerms::class);
var_dump($ref->isBacked());
var_dump($ref->getBackingType()->getName());

$dirExpected = [
    'Read' => 1,
    'MutateDirectory' => 2,
    'All' => 3,
];

$cases = WasiDirPerms::cases();
var_dump(count($cases) === count($dirExpected));

foreach ($dirExpected as $name => $value) {
    $case = constant("Wasm\\WasiDirPerms::$name");
    var_dump($case->name === $name);
    var_dump($case->value === $value);
}

var_dump(WasiDirPerms::from(1) === WasiDirPerms::Read);
var_dump(WasiDirPerms::from(3) === WasiDirPerms::All);
var_dump(WasiDirPerms::tryFrom(99));

// --- WasiFilePerms ---
$ref = new ReflectionEnum(WasiFilePerms::class);
var_dump($ref->isBacked());
var_dump($ref->getBackingType()->getName());

$fileExpected = [
    'Read' => 1,
    'Write' => 2,
    'All' => 3,
];

$cases = WasiFilePerms::cases();
var_dump(count($cases) === count($fileExpected));

foreach ($fileExpected as $name => $value) {
    $case = constant("Wasm\\WasiFilePerms::$name");
    var_dump($case->name === $name);
    var_dump($case->value === $value);
}

var_dump(WasiFilePerms::from(1) === WasiFilePerms::Read);
var_dump(WasiFilePerms::from(3) === WasiFilePerms::All);
var_dump(WasiFilePerms::tryFrom(99));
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
