# Builds build-dc\carpocalypse2.cdi from the compiled game and a PC install's DATA folder.
# The first run compresses the textures into build-dc\disc (a few minutes); later runs reuse them.
# -Iso builds build-dc\carma2-dma.iso instead: a single-session image for a console
# running DreamShell's loader (SD card, IDE or serial adapter), as TRX does it.
param([string]$Game = 'G:\Carmageddon 2 Carpocalypse Now', [string]$Sdk = 'G:\DreamSDK', [switch]$Iso, [switch]$Deflate, [switch]$Bundle, [switch]$BundleTif, [string]$Build = 'build-dc', [string]$Pvs = '.*')
$ErrorActionPreference = 'Stop'
$dc = "$Sdk\opt\toolchains\dc"
# the first python on the path that has Pillow (the SDK's own, often ahead, does not)
$python = Get-Command python -All -ErrorAction SilentlyContinue | ForEach-Object Source |
    Where-Object { & $_ -c "import importlib.util, sys; sys.exit(not importlib.util.find_spec('PIL'))"; $LASTEXITCODE -eq 0 } |
    Select-Object -First 1
$env:PATH = "$Sdk\mingw64\bin;$Sdk\usr\bin;$env:PATH" # runtime DLLs of the SDK tools
function Invoke-Tool($exe) { & $exe @args; if ($LASTEXITCODE) { throw "$exe failed ($LASTEXITCODE)" } }

# Runs one python script per job, as many at once as there are processors.
function Invoke-Parallel($jobs) {
    $running = @()
    foreach ($job in @($jobs) + @($null)) {
        while ($running.Count -and ($null -eq $job -or $running.Count -ge [Environment]::ProcessorCount)) {
            $running[0].Process.WaitForExit()
            if ($running[0].Process.ExitCode) { throw "$($running[0].Name) failed ($($running[0].Process.ExitCode))" }
            $running = @($running | Select-Object -Skip 1)
        }
        if ($null -eq $job) { continue }
        $line = ($job | ForEach-Object { "`"$_`"" }) -join ' '
        $process = Start-Process $python -ArgumentList "-I $line" -NoNewWindow -PassThru
        $null = $process.Handle # without it ExitCode stays empty
        $running += @{ Process = $process; Name = $line }
    }
}

# Assembly that only a real console rejects (no disc with it).
if ($python) { Invoke-Tool $python -I "$PSScriptRoot\tools\dreamcast\slotcheck.py" "$PSScriptRoot\src" }
else { Write-Warning 'No Python: the SH4 delay slot check was skipped' }

if (-not (Test-Path "$Game\DATA")) { throw "No DATA folder in $Game" }
Push-Location "$PSScriptRoot\$Build"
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
    robocopy $source $staged /MIR /XD @($packed | ForEach-Object { "$source\$_" }) @($packed | ForEach-Object { "$staged\$_" }) "$source\SOUND" "$staged\SOUND" /NJH /NJS /NFL /NDL /NP | Out-Null
    if ($LASTEXITCODE -ge 8) { throw "robocopy failed ($LASTEXITCODE)" }
    # the options menu gets a music slider (interface-options.c)
    if (-not $python) { throw 'Python is needed to patch INTRFACE\options.txt' }
    & $python -I "$PSScriptRoot/tools/dreamcast/options.py" "$source\INTRFACE\options.txt" "$staged\INTRFACE\options.txt"
    if ($LASTEXITCODE) { throw 'options.py failed' }
    # the sounds already as AICA ADPCM, so loading one only copies it (dc_audio.c)
    & $python -I "$PSScriptRoot/tools/dreamcast/adpcm.py" "$source\SOUND" "$staged\SOUND"
    if ($LASTEXITCODE) { throw 'adpcm.py failed' }
    # the menus' backdrops as VQ textures instead of the 1.8 MB pack (interface.c, video.c)
    Remove-Item "$staged\INTRFACE\Backdrop\*.TWT" -Force
    foreach ($file in Get-ChildItem "$source\INTRFACE\Backdrop\*.TWT") {
        Invoke-Tool .\pretex.exe --backdrop $file.FullName "$staged\INTRFACE\Backdrop\$($file.BaseName).dcb"
    }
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
    # far models of the tracks' columns, drawn where the world reaches past the retail distance (lod.py)
    if ($python) {
        $races = @(Get-ChildItem "$staged\RACES\*.TWT")
        Invoke-Parallel @($races | ForEach-Object { , @("$PSScriptRoot/tools/dreamcast/lod.py", '--gen', $_.FullName, "$($_.FullName).far") })
        foreach ($race in $races) {
            $far = "$($race.FullName).far"
            if (Test-Path $far) { Move-Item $far $race.FullName -Force }
        }
    }
    # which far columns each column can see (pvs.py, from the original textures); kept until its sources change (-Pvs: which tracks)
    if ($python) {
        Invoke-Tool "$Sdk\mingw64\bin\gcc.exe" -O2 -o pvs.exe "$PSScriptRoot\tools\dreamcast\pvs.c" -lm
        $made = (Get-Item "$PSScriptRoot\tools\dreamcast\pvs.c", "$PSScriptRoot\tools\dreamcast\pvs.py" | Measure-Object LastWriteTimeUtc -Maximum).Maximum
        foreach ($race in Get-ChildItem "$source\RACES\*.TWT" | Where-Object BaseName -match "^($Pvs)$") {
            $out = "$staged\RACES\$($race.BaseName).PVS"
            $old = Get-Item $out -ErrorAction SilentlyContinue
            if ($old -and $old.LastWriteTimeUtc -ge $made -and $old.LastWriteTimeUtc -ge $race.LastWriteTimeUtc) { continue }
            Remove-Item pvswork -Recurse -Force -ErrorAction SilentlyContinue
            New-Item -ItemType Directory pvswork | Out-Null
            Invoke-Tool $python -I "$PSScriptRoot/tools/dreamcast/pvs.py" $race.FullName "$PWD\pvs.exe" pvswork
            if (Test-Path pvswork\*.PVS) { Move-Item pvswork\*.PVS $out -Force }
        }
        Remove-Item pvswork -Recurse -Force -ErrorAction SilentlyContinue
    }
    Set-Content pretex.c.stamp ''
    # the textures the game would compress while starting, compressed here (loadtif.c, sbuffer.c)
    & $python -I "$PSScriptRoot/tools/dreamcast/boottex.py" "$PWD\pretex.exe" $source $staged
    if ($LASTEXITCODE) { throw 'boottex.py failed' }
    # The font pages, tinted and packed here instead of at every start (font.c).
    New-Item -ItemType Directory -Force "$staged\DCFONTS" | Out-Null
    Invoke-Tool .\pretex.exe --fonts $source "$staged\DCFONTS"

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

    # The loading screens (dc_loading.c): the controls pages and the runner on the
    # bar, a pedestrian of the game; need Python with Pillow.
    Remove-Item disc/SCREENS -Recurse -Force -ErrorAction SilentlyContinue
    New-Item -ItemType Directory -Force disc/SCREENS | Out-Null
    foreach ($script in 'controls.py', 'peds.py') {
        if ($python) { & $python -I "$PSScriptRoot/tools/dreamcast/$script" $Game "$PWD/disc/SCREENS" }
        if (-not $python -or $LASTEXITCODE) { Write-Warning "Python with Pillow not found or failed: $script left no loading pictures" }
    }

    # what goes on the disc is the staged DATA deflated block by block (dcz.py; read by dc_cdcache.c)
    $dataDir = $staged
    $discData = 'DATA'
    $loadBin = @()
    if ($python -and ($Deflate -or $Bundle -or $BundleTif)) { # off: in Flycast neither shortens a load (docs/dc-load-times.md)
        $dataDir = "$PWD\disc\DATAZ"
        $discData = 'DATAZ'
        $dcz = @($staged, $dataDir); if (-not $Deflate) { $dcz += '--plain' }
        & $python -I "$PSScriptRoot/tools/dreamcast/dcz.py" @dcz
        if ($LASTEXITCODE) { throw 'dcz.py failed' }
        # the small files a load opens, in one (bundle.py; read by dc_cdcache.c)
        if ($Bundle -or $BundleTif) { $only = @(); if (-not $Bundle) { $only = @('.tif') } # -BundleTif: just the loose pictures
        & $python -I "$PSScriptRoot/tools/dreamcast/bundle.py" $dataDir "$PSScriptRoot\tools\dreamcast\bootorder.txt" "$PWD\disc\LOAD.BIN" @only
        if ($LASTEXITCODE) { throw 'bundle.py failed' }; $loadBin = @("LOAD.BIN=$PWD/disc/LOAD.BIN") }
    }
    $data = $dataDir -replace '\\', '/'
    $tracks = "$PWD\disc\MUSIC" -replace '\\', '/'
    $screens = "$PWD\disc\SCREENS" -replace '\\', '/'
    # What the disc holds, so the game does not search it for what it does not (dc_disc.c).
    $root = "$PWD\disc"
    $names = @(Get-ChildItem disc\DATA, disc\MUSIC, disc\SCREENS -Recurse | ForEach-Object { $_.FullName.Substring($root.Length + 1) -replace '\\', '/' })
    [IO.File]::WriteAllText("$root\FILES.LST", (($names + 'DATA', 'MUSIC', 'SCREENS', '1ST_READ.BIN', 'FILES.LST') + @($loadBin -replace '=.*', '') -join "`n") + "`n")
    # a CDI's data is its second session, so its extents carry that offset (-C)
    $session = if ($Iso) { @() } else { @('-C', '0,11702') }
    $image = if ($Iso) { 'carma2-dma.iso' } else { 'carpocalypse2.iso' }
    # The start-up load's files lie on the disc in the order it reads them
    # (bootorder.txt, from a log of the files opened), so a drive need not seek.
    $order = @(Get-Content "$PSScriptRoot\tools\dreamcast\bootorder.txt")
    $root = "$PWD/disc" -replace '\\', '/'
    Set-Content -Encoding Ascii sort.txt (0..($order.Count - 1) | ForEach-Object { "$root/$($order[$_] -replace '^DATA/', ($discData + '/')) $($order.Count - $_)" })
    Invoke-Tool "$Sdk\usr\bin\mkisofs.exe" -quiet @session -sort sort.txt -V CARMA2 -G IP.BIN -r -J -l -graft-points -o $image 1ST_READ.BIN=1ST_READ.BIN "DATA=$data" "MUSIC=$tracks" "SCREENS=$screens" "FILES.LST=$PWD/disc/FILES.LST" @loadBin
    if (-not $Iso) {
        Invoke-Tool "$Sdk\usr\bin\cdi4dc.exe" $image carpocalypse2.cdi | Out-Null
        Remove-Item $image
        $image = 'carpocalypse2.cdi'
    }
    Remove-Item carpocalypse2.bin
    Get-Item $image
} finally { Pop-Location }
