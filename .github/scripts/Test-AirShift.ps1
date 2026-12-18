# SPDX-License-Identifier: GPL-2.0-or-later
# Only runs in disposable CI after the clean Windows artifacts have been packaged.
param([Parameter(Mandatory)][string]$Root)
$ErrorActionPreference = 'Stop'
if ($env:GITHUB_ACTIONS -ne 'true') { throw 'CI only' }
if (!$Root.StartsWith($env:RUNNER_TEMP)) { throw 'Expected isolated installer test' }
$cfg = "$root/config/obs-studio"
$video = "$env:RUNNER_TEMP/AirShift-Test"
$bin = "$root/bin/64bit"
New-Item -ItemType Directory -Force -Path "$cfg/basic/profiles/AirTest","$cfg/basic/scenes",$video | Out-Null
@'
[General]
FirstRun=true
[Basic]
Profile=AirTest
ProfileDir=AirTest
SceneCollection=AirTest
SceneCollectionFile=AirTest
'@ | Set-Content "$cfg/user.ini"
@"
[General]
Name=AirTest
[Output]
Mode=Simple
[SimpleOutput]
FilePath=$($video.Replace('\','/'))
RecFormat2=mkv
RecQuality=Small
RecEncoder=x264
[Video]
BaseCX=1280
BaseCY=720
OutputCX=1280
OutputCY=720
FPSCommon=30
"@ | Set-Content "$cfg/basic/profiles/AirTest/basic.ini"
@'
{"name":"AirTest","current_scene":"Preview A","current_program_scene":"Program B","current_transition":"Fade","transition_duration":300,"scene_order":[{"name":"Preview A"},{"name":"Program B"}],"sources":[{"id":"scene","name":"Preview A","settings":{"items":[]}},{"id":"scene","name":"Program B","settings":{"items":[]}}],"groups":[]}
'@ | Set-Content "$cfg/basic/scenes/AirTest.json"
$app = Start-Process "$bin/AirShift Studio.exe" -WorkingDirectory $bin -ArgumentList '--multi','--startrecording' -PassThru
try {
    Start-Sleep -Seconds 35
    $app.Refresh()
    Write-Output "Main window $($app.MainWindowTitle)"
    if ($app.HasExited -or !$app.Responding) { throw 'GUI startup failed' }
    if ($app.MainWindowTitle -notmatch 'AirShift Studio') { throw 'Unexpected window' }
    $log = Get-ChildItem "$cfg/logs/*.txt" | Sort-Object LastWriteTime | Select-Object -Last 1
    if (!(Select-String -Path $log.FullName -Pattern 'Recording Start')) { throw 'No recording started' }
    if (!(Select-String -Path $log.FullName -Pattern 'Preview A')) { throw 'Scene import failed' }
    if (!(Select-String -Path $log.FullName -Pattern 'Switched to Preview/Program mode')) { throw 'Studio mode missing' }
    $clip = Get-ChildItem "$video/*.mkv" | Select-Object -First 1
    if (!$clip) { throw 'No MKV created' }
    Write-Output "Recording created $($clip.Name)"
} finally {
    Get-Content "$cfg/logs/*.txt" -Tail 65 -ErrorAction SilentlyContinue
    if (!$app.HasExited) { $app.Kill($true); $app.WaitForExit() }
}
