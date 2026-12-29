param(
    [string]$EngineRoot = $env:UE_ROOT,
    [switch]$Editor
)

$ErrorActionPreference = 'Stop'
$project = Join-Path $PSScriptRoot 'Aftershift.uproject'
if (!$EngineRoot) {
    $registered = Get-ItemPropertyValue -Path 'HKLM:\SOFTWARE\EpicGames\Unreal Engine\5.7' -Name InstalledDirectory -ErrorAction SilentlyContinue
    $locations = @($registered, "$env:ProgramFiles\Epic Games\UE_5.7", 'D:\EpicGames\UE_5.7', "$HOME\Epic Games\UE_5.7")
    $EngineRoot = $locations | Where-Object {
        $_ -and (Test-Path -LiteralPath (Join-Path $_ 'Engine\Binaries\Win64\UnrealEditor.exe'))
    } | Select-Object -First 1
}
if (!$EngineRoot) { throw 'Pass -EngineRoot with your UE_5.7 installation directory.' }

$build = Join-Path $EngineRoot 'Engine\Build\BatchFiles\Build.bat'
$exe = Join-Path $EngineRoot 'Engine\Binaries\Win64\UnrealEditor.exe'
& $build AftershiftEditor Win64 Development "-Project=$project" -WaitMutex -NoHotReloadFromIDE
if ($LASTEXITCODE -ne 0) { throw "UnrealBuildTool failed with exit code $LASTEXITCODE" }

$options = @('-dx11', '-NoSplash')
if (!$Editor) {
    $options += @('-game', '-windowed', '-ResX=1280', '-ResY=720', '-ExecCmds="t.MaxFPS 60"')
}
Start-Process -FilePath $exe -ArgumentList (@('"' + $project + '"') + $options) -WindowStyle Normal
