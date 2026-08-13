$ErrorActionPreference = "Stop"

$Root = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
$LocalToolchain = Join-Path $Root ".deps\arm-gnu-toolchain-15.2.rel1\bin"

if (Test-Path (Join-Path $LocalToolchain "arm-none-eabi-gcc.exe")) {
    $env:Path = "$LocalToolchain;$env:Path"
}

if ($env:PICO_SDK_PATH) {
    $SdkDir = $env:PICO_SDK_PATH
} else {
    $SdkDir = Join-Path $Root ".deps\pico-sdk"
}

foreach ($cmd in @("git", "cmake", "arm-none-eabi-gcc")) {
    if (-not (Get-Command $cmd -ErrorAction SilentlyContinue)) {
        throw "Falta la herramienta requerida: $cmd"
    }
}

if (-not (Test-Path $SdkDir)) {
    New-Item -ItemType Directory -Force -Path (Split-Path -Parent $SdkDir) | Out-Null
    git clone --depth 1 https://github.com/raspberrypi/pico-sdk.git $SdkDir
    git -C $SdkDir submodule update --init --recursive
}

$env:PICO_SDK_PATH = $SdkDir
Write-Host "PICO_SDK_PATH=$env:PICO_SDK_PATH"
Write-Host "Toolchain=$((Get-Command arm-none-eabi-gcc).Source)"
Write-Host "Entorno preparado."
