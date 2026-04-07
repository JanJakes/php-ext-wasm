<?php

/** @generate-class-entries */

namespace Wasm {
    enum ValType: int {
        case I32 = 0;
        case I64 = 1;
        case F32 = 2;
        case F64 = 3;
        case FuncRef = 4;
        case ExternRef = 5;
    }

    enum OptLevel: int {
        case None = 0;
        case Speed = 1;
        case SpeedAndSize = 2;
    }

    enum TrapCode: int {
        case StackOverflow = 0;
        case MemoryOutOfBounds = 1;
        case HeapMisaligned = 2;
        case TableOutOfBounds = 3;
        case IndirectCallToNull = 4;
        case BadSignature = 5;
        case IntegerOverflow = 6;
        case IntegerDivisionByZero = 7;
        case BadConversionToInteger = 8;
        case UnreachableCodeReached = 9;
        case Interrupt = 10;
        case OutOfFuel = 11;
        case AtomicWaitNonSharedMemory = 12;
        case NullReference = 13;
        case ArrayOutOfBounds = 14;
        case AllocationTooLarge = 15;
        case CastFailure = 16;
    }

    enum WasiDirPerms: int {
        case Read = 1;
        case MutateDirectory = 2;
        case All = 3;
    }

    enum WasiFilePerms: int {
        case Read = 1;
        case Write = 2;
        case All = 3;
    }

    class Exception extends \Exception {}

    class CompileException extends Exception {}

    class LinkException extends Exception {}

    class TrapException extends Exception {
        public function getTrapCode(): ?TrapCode {}
        public function getWasmTrace(): array {}
    }

    class ResourceLimitException extends TrapException {}

    /**
     * @not-serializable
     * @strict-properties
     */
    final class FuncType {
        public function __construct(array $params, array $results) {}
        public function getParams(): array {}
        public function getResults(): array {}
    }

    /**
     * @not-serializable
     * @strict-properties
     */
    final class GlobalType {
        public function getValType(): ValType {}
        public function isMutable(): bool {}
    }

    /**
     * @not-serializable
     * @strict-properties
     */
    final class FrameInfo {
        public function getModuleName(): ?string {}
        public function getFuncName(): ?string {}
        public function getFuncIndex(): int {}
        public function getModuleOffset(): int {}
    }

    /**
     * @not-serializable
     * @strict-properties
     */
    final class Config {
        public function __construct() {}
        public function setCraneliftOptLevel(OptLevel $level): void {}
        public function setConsumeFuel(bool $enable): void {}
        public function setEpochInterruption(bool $enable): void {}
        public function setWasmSIMD(bool $enable): void {}
        public function setWasmThreads(bool $enable): void {}
        public function setWasmMemory64(bool $enable): void {}
    }

    /**
     * @not-serializable
     * @strict-properties
     */
    final class Engine {
        public function __construct(?Config $config = null) {}
        public function incrementEpoch(): void {}
    }

    /**
     * @not-serializable
     * @strict-properties
     */
    final class Module {
        public function __construct(Engine $engine, string $wasm) {}
        public static function fromFile(Engine $engine, string $path): Module {}
        public static function fromWat(Engine $engine, string $wat): Module {}
        public function serialize(): string {}
        public function serializeToFile(string $path): void {}
        public static function deserialize(Engine $engine, string $bytes): Module {}
        public static function deserializeFromFile(Engine $engine, string $path): Module {}
        public function exports(): array {}
        public function imports(): array {}
    }

    /**
     * @not-serializable
     * @strict-properties
     */
    final class Store {
        public function __construct(Engine $engine) {}
        public function setFuel(int $fuel): void {}
        public function getFuel(): int {}
        public function setEpochDeadline(int $ticksBeyondCurrent): void {}
        public function setLimits(
            ?int $memory = null,
            ?int $tableElements = null,
            ?int $instances = null,
            ?int $tables = null,
            ?int $memories = null,
        ): void {}
        public function setWasi(WasiConfig $wasi): void {}
    }

    /**
     * @not-serializable
     * @strict-properties
     */
    final class Linker {
        public function __construct(Engine $engine) {}
        public function defineFunc(
            string $module,
            string $name,
            FuncType $type,
            \Closure $callback,
        ): void {}
        public function defineWasi(): void {}
        public function instantiate(Store $store, Module $module): Instance {}
    }

    /**
     * @not-serializable
     * @strict-properties
     */
    final class Instance {
        public function getFunc(string $name): ?Func {}
        public function getMemory(string $name): ?Memory {}
        public function getTable(string $name): ?Table {}
        public function getGlobal(string $name): ?Global_ {}
    }

    /**
     * @not-serializable
     * @strict-properties
     */
    final class Func {
        public function call(mixed ...$args): mixed {}
        public function getType(): FuncType {}
    }

    /**
     * @not-serializable
     * @strict-properties
     */
    final class Memory {
        public function read(int $offset, int $length): string {}
        public function write(int $offset, string $data): void {}
        public function readI32(int $offset): int {}
        public function writeI32(int $offset, int $value): void {}
        public function readI64(int $offset): int {}
        public function writeI64(int $offset, int $value): void {}
        public function readF32(int $offset): float {}
        public function writeF32(int $offset, float $value): void {}
        public function readF64(int $offset): float {}
        public function writeF64(int $offset, float $value): void {}
        public function size(): int {}
        public function grow(int $deltaPages): int {}
    }

    /**
     * @not-serializable
     * @strict-properties
     */
    final class Table {
        public function get(int $index): mixed {}
        public function set(int $index, mixed $value): void {}
        public function size(): int {}
        public function grow(int $delta, mixed $init): int {}
    }

    /**
     * @not-serializable
     * @strict-properties
     */
    final class Global_ {
        public function get(): mixed {}
        public function set(mixed $value): void {}
        public function getType(): GlobalType {}
    }

    /**
     * @not-serializable
     * @strict-properties
     */
    final class Caller {
        public function getExport(string $name): Func|Memory|Table|Global_|null {}
    }

    /**
     * @not-serializable
     * @strict-properties
     */
    final class WasiConfig {
        public function __construct() {}
        public function setArgv(array $args): void {}
        public function setEnv(array $env): void {}
        public function setStdinBytes(string $data): void {}
        public function inheritStdin(): void {}
        public function inheritStdout(): void {}
        public function inheritStderr(): void {}
        public function setStdoutFile(string $path): void {}
        public function setStderrFile(string $path): void {}
        public function preopenDir(
            string $hostPath,
            string $guestPath,
            WasiDirPerms $dirPerms = WasiDirPerms::Read,
            WasiFilePerms $filePerms = WasiFilePerms::Read,
        ): void {}
    }
}
