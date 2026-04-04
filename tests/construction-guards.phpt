--TEST--
Internal-only classes throw when used uninitialized
--EXTENSIONS--
wasm
--FILE--
<?php
$cases = [
    ['Wasm\\Func', 'call', []],
    ['Wasm\\Memory', 'size', []],
    ['Wasm\\Table', 'size', []],
    ['Wasm\\Global_', 'get', []],
    ['Wasm\\Instance', 'getFunc', ['test']],
    ['Wasm\\GlobalType', 'getValType', []],
];

foreach ($cases as [$class, $method, $args]) {
    $obj = new $class();
    try {
        $obj->$method(...$args);
        echo "FAIL: $class::$method() did not throw\n";
    } catch (Wasm\Exception $e) {
        echo "OK: $class - " . $e->getMessage() . "\n";
    }
}
?>
--EXPECT--
OK: Wasm\Func - Wasm\Func object is not properly initialized
OK: Wasm\Memory - Wasm\Memory object is not properly initialized
OK: Wasm\Table - Wasm\Table object is not properly initialized
OK: Wasm\Global_ - Wasm\Global_ object is not properly initialized
OK: Wasm\Instance - Wasm\Instance object is not properly initialized
OK: Wasm\GlobalType - Wasm\GlobalType object is not properly initialized
