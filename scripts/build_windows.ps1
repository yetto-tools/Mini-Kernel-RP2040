$ErrorActionPreference = "Stop"

$Root = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
$BuildDir = Join-Path $Root "build-pico"
$LocalSdk = Join-Path $Root ".deps\pico-sdk"
$LocalToolchain = Join-Path $Root ".deps\arm-gnu-toolchain-15.2.rel1\bin"

if (-not $env:PICO_SDK_PATH) {
    if (Test-Path (Join-Path $LocalSdk "external\pico_sdk_import.cmake")) {
        $env:PICO_SDK_PATH = $LocalSdk
    } else {
        throw "PICO_SDK_PATH no está configurado. Ejecuta scripts\bootstrap_windows.ps1"
    }
}

if (Test-Path (Join-Path $LocalToolchain "arm-none-eabi-gcc.exe")) {
    $env:Path = "$LocalToolchain;$env:Path"
}

if (-not (Get-Command arm-none-eabi-gcc -ErrorAction SilentlyContinue)) {
    throw "No se encontró arm-none-eabi-gcc en PATH ni en .deps."
}

cmake -S $Root -B $BuildDir -G Ninja -DPICO_BOARD=pico
cmake --build $BuildDir --parallel
Write-Host "Compilación finalizada en: $BuildDir"
