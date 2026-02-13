$ErrorActionPreference = "Stop"

function Info($msg) { Write-Host "[setup] $msg" -ForegroundColor Cyan }

$ProjectRoot = Split-Path -Parent $PSScriptRoot
Set-Location $ProjectRoot

Info "Project root: $ProjectRoot"

# 1) Ensure vcpkg exists (local to repo: external/vcpkg)
$ExternalDir = Join-Path $ProjectRoot "external"
$VcpkgRoot = Join-Path $ExternalDir "vcpkg"

if (-not (Test-Path $ExternalDir)) {
  New-Item -ItemType Directory -Path $ExternalDir | Out-Null
}

if (-not (Test-Path $VcpkgRoot)) {
  Info "Cloning vcpkg into: $VcpkgRoot"
  git clone https://github.com/microsoft/vcpkg.git $VcpkgRoot
} else {
  Info "vcpkg already present: $VcpkgRoot"
}

Info "Bootstrapping vcpkg..."
& (Join-Path $VcpkgRoot "bootstrap-vcpkg.bat") | Out-Host

$env:VCPKG_ROOT = $VcpkgRoot
Info "VCPKG_ROOT set to: $env:VCPKG_ROOT"

# 2) Configure & build using CMake presets (uses vcpkg manifest mode)
Info "Configuring (CMake preset: windows-msvc-x64)"
cmake --preset windows-msvc-x64

Info "Building (CMake preset: windows-msvc-x64-release)"
cmake --build --preset windows-msvc-x64-release

$Exe = Join-Path $ProjectRoot "build\windows-msvc-x64\bin\Release\AC_Simulation_3D.exe"
Info "Build done."
Info "Run: `"$Exe`""


