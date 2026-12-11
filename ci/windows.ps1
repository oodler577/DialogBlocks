param([Parameter(Mandatory)][string] $Output)
$ErrorActionPreference = 'Stop'

function Invoke-Checked {
    param([string] $Command, [string[]] $Arguments)
    & $Command @Arguments
    if ($LASTEXITCODE -ne 0) { throw "$Command returned $LASTEXITCODE" }
}

$repo = Split-Path $PSScriptRoot
New-Item -ItemType Directory -Force $Output | Out-Null
$Output = (Resolve-Path $Output).Path
$env:STARTINGBLOCKS = Join-Path $repo 'StartingBlocks'
$env:WXWIN28 = Join-Path $repo 'wxWidgets-2.8.12'
$env:WXWIN28ENH = $env:WXWIN28
$env:GUIDELIB = Join-Path $env:STARTINGBLOCKS 'components\guide'
$app = Join-Path $env:STARTINGBLOCKS 'apps\dialogblocks'
$vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
$vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
if (-not $vs) { throw 'Could not locate Visual Studio C++' }
$environmentScript = Join-Path $env:RUNNER_TEMP 'dialogblocks-vcenv.cmd'
@(
    '@echo off'
    ('call "{0}\VC\Auxiliary\Build\vcvarsall.bat" x86 >nul' -f $vs)
    'if errorlevel 1 exit /b 1'
    'set'
) | Set-Content -Encoding Ascii $environmentScript
cmd.exe /d /c call $environmentScript |
    ForEach-Object {
        if ($_ -match '^([^=]+)=(.*)$') {
            [Environment]::SetEnvironmentVariable($Matches[1], $Matches[2], 'Process')
        }
    }
if ($LASTEXITCODE -ne 0) { throw 'Could not initialize the x86 toolchain' }

# Current Windows SDKs declare power events in WinUser.h. wx 2.8
# already provides a compile guard for SDKs that omit the standalone pbt.h.
$env:CL = "$env:CL /DNEED_PBT_H"
$wxArgs = '-nologo','-f','makefile.vc','BUILD=release','UNICODE=1','SHARED=0','DEBUG_INFO=1','all'
foreach ($directory in 'build\msw','contrib\build\stc') {
    Push-Location (Join-Path $env:WXWIN28 $directory)
    try { Invoke-Checked nmake.exe $wxArgs } finally { Pop-Location }
}

$project = Join-Path $app 'src\dialogblocks.vcxproj'
$xml = [xml](Get-Content -Raw $project)
$names = [System.Xml.XmlNamespaceManager]::new($xml.NameTable)
$names.AddNamespace('m', $xml.DocumentElement.NamespaceURI)
$guard = Select-String -Path (Join-Path $app 'src\symbols.h') -Pattern '^\s*#define\s+wbUSE_IPHONE\s+(\d+)' -AllMatches
if (-not $guard -or ($guard.Matches.Groups | Where-Object { $_.Value -match '^[1-9]\d*$' })) {
    throw 'Review the enabled iPhone feature and its required legacy library'
}
foreach ($link in $xml.SelectNodes('//m:AdditionalDependencies', $names)) {
    $link.InnerText = ($link.InnerText.Split(';') | Where-Object { $_ -ne 'iptklib_wx28u.lib' }) -join ';'
}
$xml.Save($project)

$msArgs = '/nologo','/m:2','/p:Configuration=Release 28 Unicode','/p:Platform=Win32','/p:PlatformToolset=v143'
Invoke-Checked msbuild.exe (@((Join-Path $env:STARTINGBLOCKS 'components\richtext\richtext.vcxproj')) + $msArgs)
Invoke-Checked msbuild.exe (@((Join-Path $app 'src\dialogblocks.sln')) + $msArgs)
$exe = Join-Path $app 'src\Release28Unicode\dialogblocks.exe'
if (-not (Test-Path $exe -PathType Leaf)) { throw "Fresh executable missing at $exe" }
if ((Get-Item $exe).VersionInfo.FileVersion -notmatch '5[.,]21') {
    throw 'Fresh executable does not report version 5.21 in its PE resource'
}

$stage = Join-Path $env:RUNNER_TEMP 'dialogblocks-stage'
New-Item -ItemType Directory (Join-Path $stage 'samples') -Force | Out-Null
Copy-Item $exe, "$app\src\dialogblocks.bin", "$app\manual\dialogblocks.chm", "$app\docs\license.txt" $stage
Copy-Item "$app\samples\Frame" "$stage\samples" -Recurse
$crt = Join-Path $env:VCToolsRedistDir 'x86\Microsoft.VC143.CRT'
if (-not (Test-Path $crt)) { throw 'Matching x86 MSVC redistributable directory not found' }
Copy-Item "$crt\*.dll" $stage

$short = (git -C $repo rev-parse --short HEAD).Trim()
Compress-Archive -Path "$stage\*" -DestinationPath "$Output\DialogBlocks-5.21-win32-unicode-$short.zip"
$unpacked = Join-Path $env:RUNNER_TEMP 'dialogblocks-unpacked'
Expand-Archive "$Output\DialogBlocks-5.21-win32-unicode-$short.zip" $unpacked
Get-ChildItem "$unpacked\samples\Frame" -File |
    Where-Object Extension -in '.cpp','.h','.xrc' | Remove-Item
$env:DIALOGBLOCKSDIR = $unpacked
Invoke-Checked python.exe @("$PSScriptRoot\smoke.py", "$unpacked\dialogblocks.exe", "$unpacked\samples\Frame\FrameProject.pjd", $Output)

$iscc = "${env:ProgramFiles(x86)}\Inno Setup 6\ISCC.exe"
if (-not (Test-Path $iscc)) { throw 'Inno Setup 6 is unavailable on this runner' }
Invoke-Checked $iscc @("/DStage=$stage", "/O$Output", "/FDialogBlocks-5.21-win32-setup-$short", "$PSScriptRoot\installer.iss")
$installed = Join-Path $env:RUNNER_TEMP 'dialogblocks-installed'
$setup = Start-Process "$Output\DialogBlocks-5.21-win32-setup-$short.exe" -ArgumentList @('/VERYSILENT','/SUPPRESSMSGBOXES','/NORESTART',"/DIR=`"$installed`"") -Wait -PassThru
if ($setup.ExitCode -ne 0) { throw "Installer returned $($setup.ExitCode)" }
$env:DIALOGBLOCKSDIR = $installed
Get-ChildItem "$installed\samples\Frame" -File |
    Where-Object Extension -in '.cpp','.h','.xrc' | Remove-Item
Invoke-Checked python.exe @("$PSScriptRoot\smoke.py", "$installed\dialogblocks.exe", "$installed\samples\Frame\FrameProject.pjd", $Output)
$uninstall = Start-Process "$installed\unins000.exe" -ArgumentList @('/VERYSILENT','/SUPPRESSMSGBOXES','/NORESTART') -Wait -PassThru
if ($uninstall.ExitCode -ne 0 -or (Test-Path "$installed\dialogblocks.exe")) { throw 'Uninstall failed' }
