--TEST--
Wasm\WasiConfig construction and methods
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\WasiConfig;
use Wasm\WasiDirPerms;
use Wasm\WasiFilePerms;

// Basic construction
$wasi = new WasiConfig();
var_dump($wasi instanceof WasiConfig);

// Class is final
$ref = new ReflectionClass(WasiConfig::class);
var_dump($ref->isFinal());

// Not cloneable
try {
    clone $wasi;
    echo "ERROR: should not be cloneable\n";
} catch (\Error $e) {
    var_dump(str_contains($e->getMessage(), 'uncloneable'));
}

// Not serializable
try {
    serialize($wasi);
    echo "ERROR: should not be serializable\n";
} catch (\Exception $e) {
    var_dump(str_contains($e->getMessage(), 'Serialization'));
}

// setArgv
$wasi->setArgv(['prog', '--flag', 'value']);
echo "setArgv: ok\n";

// setEnv
$wasi->setEnv(['HOME' => '/tmp', 'PATH' => '/usr/bin']);
echo "setEnv: ok\n";

// setStdinBytes
$wasi->setStdinBytes("hello input\n");
echo "setStdinBytes: ok\n";

// inheritStdin/inheritStdout/inheritStderr (on a fresh config)
$wasi2 = new WasiConfig();
$wasi2->inheritStdin();
echo "inheritStdin: ok\n";
$wasi2->inheritStdout();
echo "inheritStdout: ok\n";
$wasi2->inheritStderr();
echo "inheritStderr: ok\n";

// setStdoutFile / setStderrFile
$wasi3 = new WasiConfig();
$tmpOut = tempnam(sys_get_temp_dir(), 'wasi_stdout_');
$tmpErr = tempnam(sys_get_temp_dir(), 'wasi_stderr_');
$wasi3->setStdoutFile($tmpOut);
echo "setStdoutFile: ok\n";
$wasi3->setStderrFile($tmpErr);
echo "setStderrFile: ok\n";
unlink($tmpOut);
unlink($tmpErr);

// preopenDir
$wasi4 = new WasiConfig();
$wasi4->preopenDir(sys_get_temp_dir(), '/guest');
echo "preopenDir default perms: ok\n";

$wasi5 = new WasiConfig();
$wasi5->preopenDir(sys_get_temp_dir(), '/guest', WasiDirPerms::All, WasiFilePerms::All);
echo "preopenDir explicit perms: ok\n";

// preopenDir signature: 2 required, 4 total
$preopenDir = $ref->getMethod('preopenDir');
var_dump($preopenDir->getNumberOfRequiredParameters());
var_dump($preopenDir->getNumberOfParameters());

// Method signatures via reflection
$methods = [
    'setArgv' => ['params' => 1, 'return' => 'void'],
    'setEnv' => ['params' => 1, 'return' => 'void'],
    'setStdinBytes' => ['params' => 1, 'return' => 'void'],
    'inheritStdin' => ['params' => 0, 'return' => 'void'],
    'inheritStdout' => ['params' => 0, 'return' => 'void'],
    'inheritStderr' => ['params' => 0, 'return' => 'void'],
    'setStdoutFile' => ['params' => 1, 'return' => 'void'],
    'setStderrFile' => ['params' => 1, 'return' => 'void'],
];
foreach ($methods as $name => $expected) {
    $m = $ref->getMethod($name);
    $ok = $m->getNumberOfRequiredParameters() === $expected['params']
        && $m->getReturnType()->getName() === $expected['return'];
    echo "$name signature: " . ($ok ? 'ok' : 'FAIL') . "\n";
}

// Consumed WasiConfig throws on use
$engine = new \Wasm\Engine();
$store = new \Wasm\Store($engine);
$consumed = new WasiConfig();
$store->setWasi($consumed);
echo "setWasi: ok\n";

try {
    $consumed->inheritStdout();
    echo "ERROR: should have thrown\n";
} catch (\Wasm\Exception $e) {
    var_dump(str_contains($e->getMessage(), 'consumed'));
}

// Double setWasi throws
try {
    $store->setWasi($consumed);
    echo "ERROR: should have thrown\n";
} catch (\Wasm\Exception $e) {
    var_dump(str_contains($e->getMessage(), 'consumed'));
}

// Multiple configs can coexist
$c1 = new WasiConfig();
$c2 = new WasiConfig();
unset($c1);
unset($c2);
echo "multiple configs: ok\n";
?>
--EXPECT--
bool(true)
bool(true)
bool(true)
bool(true)
setArgv: ok
setEnv: ok
setStdinBytes: ok
inheritStdin: ok
inheritStdout: ok
inheritStderr: ok
setStdoutFile: ok
setStderrFile: ok
preopenDir default perms: ok
preopenDir explicit perms: ok
int(2)
int(4)
setArgv signature: ok
setEnv signature: ok
setStdinBytes signature: ok
inheritStdin signature: ok
inheritStdout signature: ok
inheritStderr signature: ok
setStdoutFile signature: ok
setStderrFile signature: ok
setWasi: ok
bool(true)
bool(true)
multiple configs: ok
