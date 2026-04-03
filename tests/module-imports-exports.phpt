--TEST--
Wasm\Module::exports() and imports() introspect a module
--EXTENSIONS--
wasm
--FILE--
<?php
use Wasm\Engine;
use Wasm\Module;
use Wasm\FuncType;
use Wasm\GlobalType;
use Wasm\ValType;

$engine = new Engine();

// Module with various exports
$wat = '(module
    (func (export "add") (param i32 i32) (result i32)
        local.get 0
        local.get 1
        i32.add
    )
    (memory (export "mem") 1 4)
    (global (export "counter") (mut i32) (i32.const 0))
    (table (export "tbl") 1 funcref)
)';
$module = Module::fromWat($engine, $wat);

// exports() returns an associative array keyed by name
$exports = $module->exports();
var_dump(is_array($exports));
var_dump(count($exports));

// Function export
var_dump($exports['add']['kind']);
var_dump($exports['add']['type'] instanceof FuncType);
$params = $exports['add']['type']->getParams();
var_dump(count($params));
var_dump($params[0] === ValType::I32);
$results = $exports['add']['type']->getResults();
var_dump(count($results));
var_dump($results[0] === ValType::I32);

// Memory export
var_dump($exports['mem']['kind']);
var_dump($exports['mem']['min']);
var_dump($exports['mem']['max']);

// Global export
var_dump($exports['counter']['kind']);
var_dump($exports['counter']['type'] instanceof GlobalType);
var_dump($exports['counter']['type']->getValType() === ValType::I32);
var_dump($exports['counter']['type']->isMutable());

// Table export
var_dump($exports['tbl']['kind']);
var_dump($exports['tbl']['element'] === ValType::FuncRef);
var_dump($exports['tbl']['min']);

// Module with imports
$wat_import = '(module
    (import "env" "log" (func (param i32)))
    (import "env" "memory" (memory 1))
)';
$module2 = Module::fromWat($engine, $wat_import);

$imports = $module2->imports();
var_dump(is_array($imports));
var_dump(count($imports));

// First import: function
var_dump($imports[0]['module']);
var_dump($imports[0]['name']);
var_dump($imports[0]['kind']);
var_dump($imports[0]['type'] instanceof FuncType);

// Second import: memory
var_dump($imports[1]['module']);
var_dump($imports[1]['name']);
var_dump($imports[1]['kind']);

// Empty module has no imports/exports
$empty = Module::fromWat($engine, '(module)');
var_dump(count($empty->exports()));
var_dump(count($empty->imports()));

echo "done\n";
?>
--EXPECT--
bool(true)
int(4)
string(4) "func"
bool(true)
int(2)
bool(true)
int(1)
bool(true)
string(6) "memory"
int(1)
int(4)
string(6) "global"
bool(true)
bool(true)
bool(true)
string(5) "table"
bool(true)
int(1)
bool(true)
int(2)
string(3) "env"
string(3) "log"
string(4) "func"
bool(true)
string(3) "env"
string(6) "memory"
string(6) "memory"
int(0)
int(0)
done
