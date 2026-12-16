[CmdletBinding()]
param(
    [string]$ReleaseDirectory,
    [string]$OutputPath
)

$ErrorActionPreference = "Stop"
$workDirectory = $null
$scriptRoot = $PSScriptRoot
$projectRoot = [IO.Path]::GetFullPath((Join-Path $scriptRoot ".."))
if ([string]::IsNullOrWhiteSpace($ReleaseDirectory)) {
    $ReleaseDirectory = Join-Path $scriptRoot "..\build\Release"
}
if ([string]::IsNullOrWhiteSpace($OutputPath)) {
    $OutputPath = Join-Path $scriptRoot "..\app\AmpleSoundRegister.exe"
}

try {
    $releasePath = (Resolve-Path -LiteralPath $ReleaseDirectory).Path
    $releaseExecutable = Join-Path $releasePath "AmpleSoundRegister.exe"
    if (-not (Test-Path -LiteralPath $releaseExecutable -PathType Leaf)) {
        throw "Release executable was not found: $releaseExecutable"
    }

    $launcherSource = Join-Path $PSScriptRoot "launcher.cpp"
    if (-not (Test-Path -LiteralPath $launcherSource -PathType Leaf)) {
        throw "Launcher source was not found: $launcherSource"
    }

    $compiler = (Get-Command g++.exe -ErrorAction Stop).Source
    $resourceCompiler = (Get-Command windres.exe -ErrorAction Stop).Source
    $iconConfiguration = Join-Path $projectRoot "icon_config.rc"
    if (-not (Test-Path -LiteralPath $iconConfiguration -PathType Leaf)) {
        throw "Icon resource configuration was not found: $iconConfiguration"
    }
    $outputFullPath = [IO.Path]::GetFullPath($OutputPath)
    $outputDirectory = Split-Path -Parent $outputFullPath
    New-Item -ItemType Directory -Force -Path $outputDirectory | Out-Null

    $workDirectory = Join-Path ([IO.Path]::GetTempPath()) (
        "AmpleSoundRegister-packager-" + [Guid]::NewGuid().ToString("N"))
    New-Item -ItemType Directory -Force -Path $workDirectory | Out-Null

    $stubPath = Join-Path $workDirectory "launcher.exe"
    $iconObjectPath = Join-Path $workDirectory "launcher_icon.o"
    $zipPath = Join-Path $workDirectory "AmpleSoundRegister.zip"
    $compileArguments = @(
        "-std=c++17",
        "-O2",
        "-s",
        "-municode",
        "-mwindows",
        "-static-libgcc",
        "-static-libstdc++",
        $launcherSource,
        $iconObjectPath,
        "-o",
        $stubPath,
        "-lole32"
    )

    Push-Location $projectRoot
    try {
        & $resourceCompiler --input-format=rc --output-format=coff $iconConfiguration $iconObjectPath
        if ($LASTEXITCODE -ne 0) {
            throw "The launcher icon compilation failed with exit code $LASTEXITCODE"
        }

        & $compiler @compileArguments
        if ($LASTEXITCODE -ne 0) {
            throw "The launcher compilation failed with exit code $LASTEXITCODE"
        }
    }
    finally {
        Pop-Location
    }

    Add-Type -AssemblyName System.IO.Compression.FileSystem
    [IO.Compression.ZipFile]::CreateFromDirectory(
        $releasePath,
        $zipPath,
        [IO.Compression.CompressionLevel]::Optimal,
        $false)

    $marker = [Text.Encoding]::ASCII.GetBytes("ASREG_ZIP_PAYLOAD_V1`n")
    $outputStream = [IO.File]::Open(
        $outputFullPath,
        [IO.FileMode]::Create,
        [IO.FileAccess]::Write,
        [IO.FileShare]::None)
    try {
        $launcherStream = [IO.File]::OpenRead($stubPath)
        $zipStream = [IO.File]::OpenRead($zipPath)
        try {
            $launcherStream.CopyTo($outputStream)
            $outputStream.Write($marker, 0, $marker.Length)
            $zipStream.CopyTo($outputStream)
        }
        finally {
            $launcherStream.Dispose()
            $zipStream.Dispose()
        }
    }
    finally {
        $outputStream.Dispose()
    }

    Write-Host "Created: $outputFullPath"
}
finally {
    if ($workDirectory -and (Test-Path -LiteralPath $workDirectory)) {
        Remove-Item -LiteralPath $workDirectory -Recurse -Force -ErrorAction SilentlyContinue
    }
}
