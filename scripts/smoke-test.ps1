# Runs the non-interactive MALFORGE samples and reports PASS / TIMEOUT / CRASH.
#
# Usage (from the repository root, after building):
#   powershell -ExecutionPolicy Bypass -File scripts\smoke-test.ps1
#   powershell -ExecutionPolicy Bypass -File scripts\smoke-test.ps1 -BuildDir build\bin\Release
#
# Only samples that need no keyboard input are executed (31 of 57). Interactive
# samples (menus, Enter prompts, hotkeys, hooks) are listed in RUNNING.md and
# must be run by hand.

param(
    [string]$BuildDir = "",
    [int]$TimeoutSeconds = 30
)

$ErrorActionPreference = "Stop"

# Locate the build output folder.
if ([string]::IsNullOrWhiteSpace($BuildDir)) {
    $candidates = @("build\bin\Release", "build\bin")
    foreach ($c in $candidates) {
        if (Test-Path (Join-Path $c "*.exe")) { $BuildDir = $c; break }
    }
}
if ([string]::IsNullOrWhiteSpace($BuildDir) -or -not (Test-Path $BuildDir)) {
    Write-Host "ERROR: no build output folder found. Build first (see RUNNING.md) or pass -BuildDir."
    exit 2
}
$BuildDir = (Resolve-Path $BuildDir).Path
Write-Host "Using build directory: $BuildDir"

# The 31 samples that do not wait for keyboard input.
$samples = @(
    "OutputDebugStringA", "Sleep_SleepEx", "IsDebuggerPresent", "NtQueryInformationProcess",
    "GetLogicalProcessorInformation", "GetUserNameA___GetComputerNameA", "CreateToolhelp32Snapshot",
    "FindWindowA", "CountClipboardFormats", "ExitWindowsEx",
    "GetTickCount_GetTickCount64", "QueryPerformanceCounter",
    "LocalTimeEnumeration", "Memory_File_Attribute", "Module_DriverEnum",
    "ProcessEnumeration", "ThreadEnumeration", "UserAccountEnumeration",
    "Data_Protection_OBF", "Dynamic_Code_Loading", "Environment_Manipulation",
    "File_System_manipulation", "Process_Creation_Injection",
    "Classic_DLL_Injection", "Memory_Copy_Operations", "Process_Manipulation_Demonstration",
    "Section_Mapping",
    "Crypto_Context", "Data_Protection", "File_Encryption", "Key_generate_deriviate"
)

# Samples whose non-zero exit code is the documented outcome.
# Dynamic_Code_Loading exits 1 when the build has no RT_RCDATA id 101 resource.
$expectedNonZero = @{ "Dynamic_Code_Loading" = 1 }

$runRoot = Join-Path $env:TEMP ("malforge_smoke_" + (Get-Date -Format "yyyyMMdd_HHmmss"))
$logDir = Join-Path $runRoot "logs"
New-Item -ItemType Directory -Force -Path $logDir | Out-Null

$results = @()
$missing = @()

foreach ($name in $samples) {
    $exe = Join-Path $BuildDir "$name.exe"
    if (-not (Test-Path $exe)) {
        $missing += $name
        $results += [pscustomobject]@{ Sample = $name; Result = "MISSING"; Seconds = 0; Note = "exe not found" }
        continue
    }

    $outFile = Join-Path $logDir "$name.out.txt"
    $errFile = Join-Path $logDir "$name.err.txt"
    $workDir = Join-Path $runRoot ("work_" + $name)
    New-Item -ItemType Directory -Force -Path $workDir | Out-Null

    $sw = [System.Diagnostics.Stopwatch]::StartNew()
    $proc = Start-Process -FilePath $exe -WorkingDirectory $workDir -PassThru -WindowStyle Hidden `
        -RedirectStandardOutput $outFile -RedirectStandardError $errFile
    # Cache the process handle; otherwise PowerShell leaves ExitCode null when
    # redirects are used (known Start-Process -PassThru behaviour).
    $null = $proc.Handle
    $finished = $proc.WaitForExit($TimeoutSeconds * 1000)
    $sw.Stop()

    if (-not $finished) {
        try { $proc.Kill() } catch { }
        $proc.WaitForExit(5000) | Out-Null
        $results += [pscustomobject]@{ Sample = $name; Result = "TIMEOUT"; Seconds = [math]::Round($sw.Elapsed.TotalSeconds, 1); Note = "killed after $TimeoutSeconds s" }
    } else {
        $code = $proc.ExitCode
        if ($null -eq $code) { $code = 0 }
        if ($code -eq 0) {
            $results += [pscustomobject]@{ Sample = $name; Result = "OK"; Seconds = [math]::Round($sw.Elapsed.TotalSeconds, 1); Note = "" }
        } elseif ($expectedNonZero.ContainsKey($name) -and $expectedNonZero[$name] -eq $code) {
            $results += [pscustomobject]@{ Sample = $name; Result = "OK"; Seconds = [math]::Round($sw.Elapsed.TotalSeconds, 1); Note = "exit $code (expected: no embedded resource)" }
        } else {
            $results += [pscustomobject]@{ Sample = $name; Result = "CRASH"; Seconds = [math]::Round($sw.Elapsed.TotalSeconds, 1); Note = "exit code $code" }
        }
    }
}

$results | Format-Table -AutoSize | Out-String -Width 200 | Write-Host

$ok = @($results | Where-Object { $_.Result -eq "OK" }).Count
$to = @($results | Where-Object { $_.Result -eq "TIMEOUT" }).Count
$cr = @($results | Where-Object { $_.Result -eq "CRASH" }).Count
$mi = @($results | Where-Object { $_.Result -eq "MISSING" }).Count

Write-Host "Summary: OK=$ok TIMEOUT=$to CRASH=$cr MISSING=$mi (total $($samples.Count))"
Write-Host "Logs: $logDir"

if ($mi -gt 0) { Write-Host ("Missing executables: " + ($missing -join ", ")) }

# Exit non-zero if anything failed so this can be used in CI or scripts.
if ($to -gt 0 -or $cr -gt 0 -or $mi -gt 0) { exit 1 } else { exit 0 }
