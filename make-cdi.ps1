# Builds build-dc\carpocalypse2.cdi from the compiled game and a PC install's DATA folder.
param([string]$Game = 'G:\Carmageddon 2 Carpocalypse Now', [string]$Sdk = 'G:\DreamSDK')
$ErrorActionPreference = 'Stop'
$dc = "$Sdk\opt\toolchains\dc"
$env:PATH = "$Sdk\mingw64\bin;$Sdk\usr\bin;$env:PATH" # runtime DLLs of the SDK tools
function Invoke-Tool($exe) { & $exe @args; if ($LASTEXITCODE) { throw "$exe failed ($LASTEXITCODE)" } }

if (-not (Test-Path "$Game\DATA")) { throw "No DATA folder in $Game" }
Push-Location "$PSScriptRoot\build-dc"
try {
    Invoke-Tool "$dc\sh-elf\bin\sh-elf-objcopy.exe" -R .stack -O binary carpocalypse2 carpocalypse2.bin
    Invoke-Tool "$dc\kos\utils\scramble\scramble.exe" carpocalypse2.bin 1ST_READ.BIN
    Invoke-Tool "$dc\kos\utils\makeip\makeip.exe" -f -g CARPOCALYPSE2 IP.BIN
    $data = "$Game\DATA" -replace '\\', '/'
    Invoke-Tool "$Sdk\usr\bin\mkisofs.exe" -quiet -C '0,11702' -V CARMA2 -G IP.BIN -r -J -l -graft-points -o carpocalypse2.iso 1ST_READ.BIN=1ST_READ.BIN "DATA=$data"
    Invoke-Tool "$Sdk\usr\bin\cdi4dc.exe" carpocalypse2.iso carpocalypse2.cdi | Out-Null
    Remove-Item carpocalypse2.iso, carpocalypse2.bin
    Get-Item carpocalypse2.cdi
} finally { Pop-Location }
