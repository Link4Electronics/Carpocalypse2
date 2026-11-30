# Builds build-dc\carpocalypse2.cdi from the compiled game and a PC install's DATA folder.
# The first run compresses the textures into build-dc\disc (a few minutes); later runs reuse them.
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

    # The disc gets a copy of DATA whose world textures are already VQ compressed.
    Invoke-Tool "$Sdk\mingw64\bin\gcc.exe" -O2 -o pretex.exe "$PSScriptRoot\tools\dreamcast\pretex.c"
    Invoke-Tool .\pretex.exe --test
    $source = (Resolve-Path "$Game\DATA").Path
    $staged = "$PWD\disc\DATA"
    $packed = 'CARS', 'DRONES', 'PEDS', 'RACES' # packs whose PIXIES are world textures
    robocopy $source $staged /MIR /XD @($packed | ForEach-Object { "$source\$_" }) @($packed | ForEach-Object { "$staged\$_" }) /NJH /NJS /NFL /NDL /NP | Out-Null
    if ($LASTEXITCODE -ge 8) { throw "robocopy failed ($LASTEXITCODE)" }
    $tool = (Get-Item pretex.c.stamp -ErrorAction SilentlyContinue).LastWriteTimeUtc
    $sources = Get-Item "$PSScriptRoot\tools\dreamcast\pretex.c", "$PSScriptRoot\src\brender\drivers\dcrend\vq.h"
    $changed = ($sources | Measure-Object LastWriteTimeUtc -Maximum).Maximum
    $redo = -not $tool -or $tool -lt $changed
    foreach ($dir in $packed) {
        foreach ($file in Get-ChildItem "$source\$dir" -Recurse -File) {
            $out = $staged + $file.FullName.Substring($source.Length)
            $old = Get-Item -LiteralPath $out -ErrorAction SilentlyContinue
            if (-not $redo -and $old -and $old.LastWriteTimeUtc -ge $file.LastWriteTimeUtc) { continue }
            New-Item -ItemType Directory -Force (Split-Path $out) | Out-Null
            if ($file.Extension -eq '.twt') { Invoke-Tool .\pretex.exe $file.FullName $out }
            else { Copy-Item -LiteralPath $file.FullName $out -Force }
        }
    }
    Set-Content pretex.c.stamp ''

    # The PC version's music (MUSIC\Track02.ogg, ...) goes on the disc as headerless
    # AICA ADPCM, which the game streams (dc_music.c reads this rate).
    New-Item -ItemType Directory -Force disc\MUSIC | Out-Null
    $music = @(Get-ChildItem "$Game\music\Track*.ogg" -ErrorAction SilentlyContinue | Sort-Object Name)
    if ($music -and -not (Get-Command ffmpeg -ErrorAction SilentlyContinue)) {
        Write-Warning 'ffmpeg not found: building the disc without music'
        $music = @()
    }
    $number = 2
    foreach ($file in $music) {
        if ($file.BaseName -ne ('Track{0:d2}' -f $number)) { throw "Music tracks must be numbered from 02 without gaps: $($file.Name)" }
        $number++
        $out = "$PWD\disc\MUSIC\$($file.BaseName.ToUpper()).ADP"
        $old = Get-Item $out -ErrorAction SilentlyContinue
        if ($old -and $old.LastWriteTimeUtc -ge $file.LastWriteTimeUtc) { continue }
        # (the stream driver swaps the channels, so they go in swapped)
        Invoke-Tool ffmpeg -v error -y -i $file.FullName -af 'pan=stereo|c0=c1|c1=c0' -ar 32000 '-c:a' adpcm_yamaha -map_metadata -1 -bitexact "$out.wav"
        $wav = [IO.File]::ReadAllBytes("$out.wav")
        $start = [Text.Encoding]::ASCII.GetString($wav, 0, 256).IndexOf('data') + 8
        if ($start -lt 8) { throw "No data chunk in $out.wav" }
        $stream = [IO.File]::Create($out)
        $stream.Write($wav, $start, $wav.Length - $start)
        $stream.Close()
        Remove-Item "$out.wav"
    }

    $data = $staged -replace '\\', '/'
    $tracks = "$PWD\disc\MUSIC" -replace '\\', '/'
    Invoke-Tool "$Sdk\usr\bin\mkisofs.exe" -quiet -C '0,11702' -V CARMA2 -G IP.BIN -r -J -l -graft-points -o carpocalypse2.iso 1ST_READ.BIN=1ST_READ.BIN "DATA=$data" "MUSIC=$tracks"
    Invoke-Tool "$Sdk\usr\bin\cdi4dc.exe" carpocalypse2.iso carpocalypse2.cdi | Out-Null
    Remove-Item carpocalypse2.iso, carpocalypse2.bin
    Get-Item carpocalypse2.cdi
} finally { Pop-Location }
