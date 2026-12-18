# SPDX-License-Identifier: GPL-2.0-or-later
$ErrorActionPreference = 'Stop'
$dir = (Resolve-Path 'build_x64/install').Path
$bin = "$dir/bin/64bit"
$exe = "$bin/AirShift Studio.exe"

# App-local release CRT for the GUI, codecs and separate Chromium process.
# Capture helpers and virtual camera modules link the static runtime.
$vswhere = "${env:ProgramFiles(x86)}/Microsoft Visual Studio/Installer/vswhere.exe"
$vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
if (!$vs) { throw 'MSVC tools not found' }
$crt = Get-Item "$vs/VC/Redist/MSVC/*/x64/Microsoft.VC*.CRT/msvcp140.dll" |
    Sort-Object { $_.VersionInfo.FileVersionRaw } -Descending | Select-Object -First 1
if (!$crt -or $crt.VersionInfo.FileMinorPart -lt 40) { throw 'Current release CRT not found' }
foreach ($target in @($bin, "$dir/core/obs-browser")) {
    Copy-Item "$($crt.DirectoryName)/*.dll" -Destination $target -Force
    foreach ($dll in 'msvcp140.dll','vcruntime140.dll','vcruntime140_1.dll') {
        if (!(Test-Path "$target/$dll")) { throw "Missing runtime $target/$dll" }
    }
}
Copy-Item COPYING,packaging/nueva-uncion/portable_mode.txt,packaging/nueva-uncion/disable_updater.txt $dir
# Validate the actual PE subsystem, not just the CMake flag.
$bytes = [IO.File]::ReadAllBytes($exe)
$pe = [BitConverter]::ToInt32($bytes, 60)
if ([BitConverter]::ToUInt16($bytes, $pe + 4) -ne 0x8664 -or
    [BitConverter]::ToUInt16($bytes, $pe + 92) -ne 2) { throw 'Expected x64 Windows GUI application' }
$info = (Get-Item $exe).VersionInfo
if ($info.OriginalFilename -ne 'AirShift Studio.exe' -or $info.ProductName -ne 'AirShift Studio') {
    throw 'Unexpected Windows executable metadata'
}
Add-Type -AssemblyName System.Drawing
$icon = [Drawing.Icon]::ExtractAssociatedIcon($exe)
if (!$icon) { throw 'Missing application icon' }
$icon.Dispose()
$test = Start-Process $exe -WorkingDirectory $bin -ArgumentList '--version' -PassThru
if (!$test.WaitForExit(30000) -or $test.ExitCode) { throw 'Runtime startup failed' }
