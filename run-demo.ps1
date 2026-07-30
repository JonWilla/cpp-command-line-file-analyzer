$ErrorActionPreference = "Stop"

$possibleExecutables = @(
    (Join-Path $PSScriptRoot "cmake-build-debug\file-analyzer.exe"),
    (Join-Path $PSScriptRoot "cmake-build-release\file-analyzer.exe"),
    (Join-Path $PSScriptRoot "build\Release\file-analyzer.exe"),
    (Join-Path $PSScriptRoot "build\file-analyzer.exe")
)

$executable = $possibleExecutables |
        Where-Object { Test-Path $_ } |
        Select-Object -First 1

if (-not $executable) {
    throw "file-analyzer.exe was not found. Build the file-analyzer target in CLion first."
}

& $executable analyze (Join-Path $PSScriptRoot "sample-data\project-notes.txt") --top 8
& $executable search (Join-Path $PSScriptRoot "sample-data\project-notes.txt") "analyzer"
& $executable scan (Join-Path $PSScriptRoot "sample-data") --recursive