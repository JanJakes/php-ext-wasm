--TEST--
Wasm exception class hierarchy
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\Exception;
use Wasm\CompileException;
use Wasm\LinkException;
use Wasm\TrapException;
use Wasm\ResourceLimitException;

// All classes exist
var_dump(class_exists(Exception::class));
var_dump(class_exists(CompileException::class));
var_dump(class_exists(LinkException::class));
var_dump(class_exists(TrapException::class));
var_dump(class_exists(ResourceLimitException::class));

// Wasm\Exception extends \Exception
$e = new Exception('test');
var_dump($e instanceof \Exception);
var_dump($e->getMessage() === 'test');

// CompileException extends Wasm\Exception
$e = new CompileException('compile error');
var_dump($e instanceof Exception);
var_dump($e instanceof \Exception);
var_dump($e->getMessage() === 'compile error');

// LinkException extends Wasm\Exception
$e = new LinkException('link error');
var_dump($e instanceof Exception);
var_dump($e instanceof \Exception);
var_dump($e->getMessage() === 'link error');

// TrapException extends Wasm\Exception
$e = new TrapException('trap');
var_dump($e instanceof Exception);
var_dump($e instanceof \Exception);
var_dump($e->getMessage() === 'trap');

// ResourceLimitException extends TrapException
$e = new ResourceLimitException('limit');
var_dump($e instanceof TrapException);
var_dump($e instanceof Exception);
var_dump($e instanceof \Exception);
var_dump($e->getMessage() === 'limit');

// Verify classes are not interchangeable across branches
$e = new CompileException('x');
var_dump(!($e instanceof TrapException));
var_dump(!($e instanceof LinkException));

$e = new LinkException('x');
var_dump(!($e instanceof TrapException));
var_dump(!($e instanceof CompileException));
?>
--EXPECT--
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
