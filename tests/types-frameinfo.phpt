--TEST--
Wasm\FrameInfo class structure via reflection
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\FrameInfo;

$ref = new ReflectionClass(FrameInfo::class);

// Final class
var_dump($ref->isFinal());

// Has expected methods
var_dump($ref->hasMethod('getModuleName'));
var_dump($ref->hasMethod('getFuncName'));
var_dump($ref->hasMethod('getFuncIndex'));
var_dump($ref->hasMethod('getModuleOffset'));

// getModuleName returns ?string
$m = $ref->getMethod('getModuleName');
var_dump($m->isPublic());
$rt = $m->getReturnType();
var_dump($rt->allowsNull());
var_dump($rt->getName());

// getFuncName returns ?string
$m = $ref->getMethod('getFuncName');
var_dump($m->isPublic());
$rt = $m->getReturnType();
var_dump($rt->allowsNull());
var_dump($rt->getName());

// getFuncIndex returns int
$m = $ref->getMethod('getFuncIndex');
var_dump($m->isPublic());
$rt = $m->getReturnType();
var_dump($rt->getName());

// getModuleOffset returns int
$m = $ref->getMethod('getModuleOffset');
var_dump($m->isPublic());
$rt = $m->getReturnType();
var_dump($rt->getName());

// Not cloneable
try {
    $fi = new FrameInfo();
    clone $fi;
    echo "ERROR: should not be cloneable\n";
} catch (\Error $e) {
    var_dump(str_contains($e->getMessage(), 'uncloneable'));
}

// Not serializable
try {
    serialize(new FrameInfo());
    echo "ERROR: should not be serializable\n";
} catch (\Exception $e) {
    var_dump(str_contains($e->getMessage(), 'Serialization'));
}

// Default values when constructed without internal setup
$fi = new FrameInfo();
var_dump($fi->getModuleName());
var_dump($fi->getFuncName());
var_dump($fi->getFuncIndex());
var_dump($fi->getModuleOffset());
?>
--EXPECT--
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
string(6) "string"
bool(true)
bool(true)
string(6) "string"
bool(true)
string(3) "int"
bool(true)
string(3) "int"
bool(true)
bool(true)
NULL
NULL
int(0)
int(0)
