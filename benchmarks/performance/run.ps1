param(
    [string]$Interpreter = "../../TRG-interpreter.exe",
    [string]$Vm = "../../TRGVM.exe",
    [int]$Runs = 5
)
$ErrorActionPreference = "Stop"
$here = Split-Path -Parent $MyInvocation.MyCommand.Path
Push-Location $here
try {
    $gxx = Get-Command g++ -ErrorAction SilentlyContinue
    $javac = Get-Command javac -ErrorAction SilentlyContinue
    if (-not $gxx) { throw "g++ is required for the native C++ baseline." }
    if (-not $javac) { throw "javac is required for the Java baseline." }
    if (-not (Test-Path $Vm)) { throw "Build TRGVM.exe first with build-portable-vm.bat." }
    if (-not (Test-Path $Interpreter)) { Write-Warning "TRG interpreter not found; interpreted results will be skipped." }

    & $gxx.Source -O2 -std=c++17 arithmetic_loop.cpp -o arithmetic_loop_cpp.exe
    if ($LASTEXITCODE -ne 0) { throw "C++ baseline compilation failed." }
    & $javac.Source ArithmeticLoop.java
    if ($LASTEXITCODE -ne 0) { throw "Java baseline compilation failed." }
    & $Vm compile arithmetic_loop.trg -o arithmetic_loop.trgb
    if ($LASTEXITCODE -ne 0) { throw "TRG bytecode compilation failed." }

    function Measure-CommandMedian([string]$Name, [scriptblock]$Action) {
        $times = @()
        for ($n = 0; $n -lt $Runs; $n++) {
            $watch = [Diagnostics.Stopwatch]::StartNew()
            & $Action
            $code = $LASTEXITCODE
            $watch.Stop()
            if ($code -ne 0) { throw "$Name exited with code $code" }
            $times += $watch.Elapsed.TotalMilliseconds
        }
        $sorted = @($times | Sort-Object)
        $median = $sorted[[int][Math]::Floor($sorted.Count / 2)]
        [pscustomobject]@{ Runtime = $Name; MedianMs = [Math]::Round($median, 3); SamplesMs = ($times -join ", ") }
    }

    $results = @()
    $results += Measure-CommandMedian "TRG bytecode" { & $Vm run arithmetic_loop.trgb }
    if (Test-Path $Interpreter) { $results += Measure-CommandMedian "TRG interpreter" { & $Interpreter arithmetic_loop.trg } }
    $results += Measure-CommandMedian "C++ -O2" { & .\\arithmetic_loop_cpp.exe }
    $results += Measure-CommandMedian "Java (JVM startup included)" { & java ArithmeticLoop }
    $results | Format-Table -AutoSize
    Write-Host "Workload: sum integers 0..999,999. All runtimes include process startup; Java includes JVM startup."
    Write-Host "Check identical output (499999500000) before comparing results."
}
finally { Pop-Location }
