param(
    [switch] $BuildOnly,
    [switch] $RunOnly
)

$ErrorActionPreference = 'Continue'

# Корень проекта — родитель папки .zed, в которой лежит этот скрипт.
$Root = Split-Path -Parent -Path $PSScriptRoot

# g++ может быть не в PATH, если Zed запущен до установки компилятора.
$mingwBin = Join-Path $env:USERPROFILE 'gcc\bin'
if (Test-Path -LiteralPath $mingwBin) {
    $env:PATH = "$mingwBin;$env:PATH"
}

$buildDir = Join-Path $Root 'build'
$exe = Join-Path $buildDir 'GOTYFlight.exe'
if ($RunOnly -and -not (Test-Path -LiteralPath $exe)) {
    Write-Host '==> GOTYFlight.exe not found. Run Compile only (C) or Compile & Run (C) first.' -ForegroundColor Red
    exit 1
}
if (-not (Test-Path -LiteralPath $buildDir)) {
    New-Item -ItemType Directory -Path $buildDir | Out-Null
}

$sources = @(
    (Join-Path $Root 'main.cpp'),
    (Join-Path $Root 'base\Location.cpp'),
    (Join-Path $Root 'base\Point.cpp'),
    (Join-Path $Root 'obstacles\Obstacle.cpp'),
    (Join-Path $Root 'planes\Plane.cpp'),
    (Join-Path $Root 'planes\MagicPlane.cpp'),
    (Join-Path $Root 'planes\BrokenPlane.cpp'),
    (Join-Path $Root 'planes\FlappyPlane.cpp'),
    (Join-Path $Root 'objects\Rockets.cpp'),
    (Join-Path $Root 'objects\StarBonus.cpp'),
    (Join-Path $Root 'towers\Tower.cpp'),
    (Join-Path $Root 'towers\MagicTower.cpp'),
    (Join-Path $Root 'towers\CrystalTower.cpp')
)

# F5 без -BuildOnly: если exe уже собран и исходники не менялись —
# компиляцию пропускаем и сразу запускаем. -BuildOnly (Alt+F6) собирает всегда.
# -RunOnly запускает готовый exe вообще без проверки исходников.
$needBuild = $true
if ($RunOnly) {
    $needBuild = $false
}
elseif (-not $BuildOnly -and (Test-Path -LiteralPath $exe)) {
    $headerPaths = @('base','obstacles','objects','planes','towers') | ForEach-Object {
        Get-ChildItem -Path (Join-Path $Root $_) -Filter '*.h' -File |
            Select-Object -ExpandProperty FullName
    }
    $allSrc = @($sources) + @((Join-Path $Root 'gameSettings.h')) + @($headerPaths)
    $newestSrc = ($allSrc | ForEach-Object {
        (Get-Item -LiteralPath $_).LastWriteTime
    } | Measure-Object -Maximum).Maximum
    if ((Get-Item -LiteralPath $exe).LastWriteTime -ge $newestSrc) {
        $needBuild = $false
        Write-Host '==> Up to date, skipping compile (Alt+F6 forces rebuild)' -ForegroundColor Green
    }
}

if ($needBuild) {
    $gpp = Get-Command g++ -ErrorAction SilentlyContinue
    if ($null -eq $gpp) {
        Write-Host 'g++ not found. Add C:\Users\<user>\gcc\bin to PATH.' -ForegroundColor Red
        exit 1
    }

    Write-Host '==> Compiling GOTYFlight' -ForegroundColor Cyan
    & $gpp.Source -std=c++17 -O2 -g -Wall -Wextra `
        -I (Join-Path $Root 'base') `
        -I (Join-Path $Root 'obstacles') `
        -I (Join-Path $Root 'objects') `
        -I (Join-Path $Root 'planes') `
        -I (Join-Path $Root 'towers') `
        -o $exe `
        $sources `
        -lgdi32 -luser32
    if ($LASTEXITCODE -ne 0) {
        Write-Host '==> Build FAILED' -ForegroundColor Red
        exit $LASTEXITCODE
    }
    Write-Host "==> Build OK -> $exe" -ForegroundColor Green
}

if ($BuildOnly) {
    exit 0
}

Write-Host '==> Running GOTYFlight.exe (press ESC in the game to quit)' -ForegroundColor Cyan
Write-Host '------------------------------------------------------------'
Push-Location -LiteralPath $Root
try {
    & $exe
    $runCode = $LASTEXITCODE
}
finally {
    Pop-Location
}
Write-Host '------------------------------------------------------------'
if ($runCode -ne 0) {
    Write-Host "==> Program exited with code $runCode" -ForegroundColor Yellow
}
else {
    Write-Host '==> Program finished (exit code 0)' -ForegroundColor Green
}
exit $runCode
