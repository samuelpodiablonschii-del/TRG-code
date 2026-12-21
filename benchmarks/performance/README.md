# TRG runtime performance benchmarks

This folder provides a small, repeatable arithmetic-loop workload for comparing the TRG source interpreter, TRGVM bytecode, optimised native C++, and Java.

## Run on Windows

1. Build the bytecode runtime with `build-portable-vm.bat`.
2. Build the standalone interpreter with `build-interpreter.bat` if you want the interpreted result.
3. Install a C++17 compiler and a JDK (both `g++` and `javac` must be on PATH).
4. Run:

```powershell
powershell -ExecutionPolicy Bypass -File benchmarks/performance/run.ps1
```

The runner compiles the reference implementations, runs each available runtime five times, and reports the median wall-clock time. It checks process exit codes. Confirm that every runtime prints `499999500000` before using the timing results.

## Important interpretation notes

- This is an initial arithmetic/loop microbenchmark, not a general language ranking.
- Process startup is included for every runtime. Java's JVM startup is explicitly included, so this is not a warmed-up steady-state JVM benchmark.
- The benchmark does not establish that TRG is faster than other language runtimes overall. Add string, function-call, collection, allocation, and I/O workloads before making broad claims.
- Run release builds, close background workloads, use the same machine and power mode, and compare medians across multiple sessions.
- Do not use benchmark results from a debug build to claim release performance.
