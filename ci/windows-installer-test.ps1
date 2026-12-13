param(
    [Parameter(Mandatory)][string] $Setup,
    [Parameter(Mandatory)][string] $Stage,
    [Parameter(Mandatory)][string] $Version,
    [Parameter(Mandatory)][string] $Output
)
$ErrorActionPreference = 'Stop'

$work = Join-Path $env:RUNNER_TEMP 'DialogBlocks installer test'
New-Item -ItemType Directory -Path $work | Out-Null
$logDirectory = Join-Path $Output 'installer-tests'
New-Item -ItemType Directory -Path $logDirectory | Out-Null
$uninstallKey = 'Software\Microsoft\Windows\CurrentVersion\Uninstall'
$appIds = 'DialogBlocks', 'DialogBlocks-CI-5.21', 'DialogBlocks-CI-5.22'

function Invoke-Installer {
    param(
        [string] $File,
        [string] $Case,
        [string[]] $Extra = @(),
        [string] $ExpectedLog,
        [switch] $Rejected
    )
    $log = Join-Path $logDirectory "$Case.log"
    $arguments = @('/VERYSILENT', '/SUPPRESSMSGBOXES', '/NORESTART', "/LOG=`"$log`"") + $Extra
    $process = Start-Process -FilePath $File -ArgumentList $arguments -PassThru
    if (-not $process.WaitForExit(90000)) {
        Stop-Process -Id $process.Id -Force
        throw "$Case did not finish. See $log."
    }
    if (($process.ExitCode -ne 0) -ne $Rejected.IsPresent) {
        throw "$Case returned $($process.ExitCode). See $log."
    }
    if ($ExpectedLog -and -not (Select-String -LiteralPath $log -SimpleMatch -Quiet $ExpectedLog)) {
        throw "$Case did not log '$ExpectedLog'. See $log."
    }
}

function Get-Registrations {
    $scopes = @(
        @{ Hive = 'CurrentUser'; View = 'Registry32' }
        @{ Hive = 'LocalMachine'; View = 'Registry32' }
        @{ Hive = 'LocalMachine'; View = 'Registry64' }
    )
    foreach ($scope in $scopes) {
        $hive = [Microsoft.Win32.RegistryKey]::OpenBaseKey($scope.Hive, $scope.View)
        try {
            foreach ($appId in $appIds) {
                $key = $hive.OpenSubKey("$uninstallKey\${appId}_is1")
                if (-not $key) { continue }
                try {
                    [pscustomobject]@{
                        Id = $appId
                        Hive = $scope.Hive
                        View = $scope.View
                        Version = $key.GetValue('DisplayVersion')
                        Path = $key.GetValue('InstallLocation').TrimEnd('\')
                        Uninstaller = $key.GetValue('UninstallString').Trim('"')
                    }
                } finally {
                    $key.Dispose()
                }
            }
        } finally {
            $hive.Dispose()
        }
    }
}

function Assert-Registration {
    param([string] $ExpectedVersion, [string] $Directory, [string] $Hive)
    $entries = @(Get-Registrations)
    if ($entries.Count -ne 1 -or $entries[0].Id -ne 'DialogBlocks' -or
        $entries[0].Version -ne $ExpectedVersion -or $entries[0].Path -ne $Directory -or
        $entries[0].Hive -ne $Hive -or $entries[0].View -ne 'Registry32') {
        throw "Expected one $Hive registration for $ExpectedVersion at $Directory. Found: $($entries | ConvertTo-Json -Compress)"
    }
    if (-not (Test-Path -LiteralPath $entries[0].Uninstaller -PathType Leaf)) {
        throw "Registered uninstaller is missing: $($entries[0].Uninstaller)"
    }
    $entries[0].Uninstaller
}

function Assert-FileHash {
    param([string] $Path, [string] $ExpectedHash)
    if ((Get-FileHash -LiteralPath $Path).Hash -ne $ExpectedHash) {
        throw "Unexpected file content at $Path"
    }
}

function Save-OriginalSetup {
    $zip = Join-Path $work 'julian-smart-original.zip'
    $file = Join-Path $work 'DialogBlocks-5.21-Setup.exe'
    Invoke-WebRequest -UseBasicParsing -Uri 'https://www.juliansmart.com/downloads/DialogBlocks-2026-10-19.zip' -OutFile $zip
    Add-Type -AssemblyName System.IO.Compression.FileSystem
    $archive = [IO.Compression.ZipFile]::OpenRead($zip)
    try {
        $entry = $archive.GetEntry('StartingBlocks/apps/dialogblocks/deliver/DialogBlocks-5.21-Setup.exe')
        if (-not $entry) { throw 'Original 5.21 installer entry is missing from the source archive' }
        [IO.Compression.ZipFileExtensions]::ExtractToFile($entry, $file)
    } finally {
        $archive.Dispose()
    }
    Assert-FileHash $file 'EA333F50A6FE0A0409B2D5198ABE9E63548DFDB446AB0F8689379FCB327205B7'
    Remove-Item -LiteralPath $zip
    $file
}

if (@(Get-Registrations).Count) { throw 'Installer tests require a clean disposable Windows runner' }

$fresh = Join-Path $work 'per-user install'
$legacy = Join-Path $work 'original install'
$unexpected = Join-Path $work 'unexpected target'
$project = Join-Path $work 'my project.pjd'
$projectHash = (Get-FileHash -LiteralPath "$Stage\samples\Frame\FrameProject.pjd").Hash
$programHash = (Get-FileHash -LiteralPath "$Stage\dialogblocks.exe").Hash
Copy-Item -LiteralPath "$Stage\samples\Frame\FrameProject.pjd" -Destination $project

New-Item -ItemType Directory -Path $unexpected | Out-Null
Copy-Item -LiteralPath "$Stage\dialogblocks.exe" -Destination $unexpected
Invoke-Installer $Setup 'unregistered-copy' -Extra @("/DIR=`"$unexpected`"") -Rejected -ExpectedLog 'An unregistered DialogBlocks copy'
Assert-FileHash "$unexpected\dialogblocks.exe" $programHash

Invoke-Installer $Setup 'fresh-install' -Extra @("/DIR=`"$fresh`"") -ExpectedLog "Install DialogBlocks $Version"
$uninstaller = Assert-Registration $Version $fresh 'CurrentUser'
& python.exe "$PSScriptRoot\stage-notices.py" windows $fresh --check
if ($LASTEXITCODE -ne 0) { throw 'The fresh install is missing its license notices' }
& python.exe "$PSScriptRoot\smoke.py" "$fresh\dialogblocks.exe" "$fresh\samples\Frame\FrameProject.pjd" "$Output\installed"
if ($LASTEXITCODE -ne 0) { throw 'The installed copy failed the DialogBlocks generation checks' }

Remove-Item -LiteralPath "$fresh\dialogblocks.exe"
Set-Content -LiteralPath "$fresh\dialogblocks.bin" -Value 'damaged test payload'
Invoke-Installer $Setup 'same-version-repair' -ExpectedLog "Repair/reinstall DialogBlocks $Version"
if ((Assert-Registration $Version $fresh 'CurrentUser') -ne $uninstaller) { throw 'Repair changed the registered uninstaller' }
Assert-FileHash "$fresh\dialogblocks.exe" $programHash
Assert-FileHash "$fresh\dialogblocks.bin" (Get-FileHash -LiteralPath "$Stage\dialogblocks.bin").Hash

$key = "HKCU:\$uninstallKey\DialogBlocks_is1"
try {
    Set-ItemProperty -LiteralPath $key -Name DisplayVersion -Value '5.22'
    Invoke-Installer $Setup 'newer-version' -Rejected -ExpectedLog 'A newer version of DialogBlocks (5.22)'
    Assert-FileHash "$fresh\dialogblocks.exe" $programHash
} finally {
    Set-ItemProperty -LiteralPath $key -Name DisplayVersion -Value $Version
}
$conflict = "HKCU:\$uninstallKey\DialogBlocks-CI-5.22_is1"
New-Item -Path $conflict | Out-Null
try {
    Invoke-Installer $Setup 'conflicting-installations' -Rejected -ExpectedLog 'Multiple DialogBlocks installations are registered'
    Assert-FileHash "$fresh\dialogblocks.exe" $programHash
} finally {
    Remove-Item -LiteralPath $conflict
}
Invoke-Installer $uninstaller 'fresh-uninstall'
if ((Test-Path -LiteralPath "$fresh\dialogblocks.exe") -or @(Get-Registrations).Count) {
    throw 'Fresh uninstall left a program or uninstall registration behind'
}

$original = Save-OriginalSetup
Invoke-Installer $original 'original-install' -Extra @("/DIR=`"$legacy`"")
$uninstaller = Assert-Registration '5.21' $legacy 'LocalMachine'
$originalProgramHash = (Get-FileHash -LiteralPath "$legacy\dialogblocks.exe").Hash
$settings = Join-Path $legacy 'settings.cnf'
$template = Join-Path $legacy 'my template.pjd'
Set-Content -LiteralPath $settings -Value '[test profile]'
Copy-Item -LiteralPath $project -Destination $template
$settingsHash = (Get-FileHash -LiteralPath $settings).Hash

Invoke-Installer $Setup 'scope-mismatch' -Rejected -ExpectedLog 'Run Setup with /ALLUSERS'
Invoke-Installer $Setup 'different-update-path' -Extra @('/ALLUSERS', "/DIR=`"$unexpected`"") -Rejected -ExpectedLog 'must use the registered directory'
if ((Assert-Registration '5.21' $legacy 'LocalMachine') -ne $uninstaller) { throw 'Rejected update changed the registered uninstaller' }
Assert-FileHash "$legacy\dialogblocks.exe" $originalProgramHash

$license = Join-Path $legacy 'license.txt'
$savedLicense = Join-Path $work 'original-license.txt'
if (Test-Path -LiteralPath $license) { Move-Item -LiteralPath $license -Destination $savedLicense }
New-Item -ItemType Directory -Path $license | Out-Null
$originalDataHash = (Get-FileHash -LiteralPath "$legacy\dialogblocks.bin").Hash
try {
    Invoke-Installer $Setup 'failed-update-copy' -Extra @('/ALLUSERS') -Rejected -ExpectedLog 'Restored previous program file'
} finally {
    Remove-Item -LiteralPath $license
    if (Test-Path -LiteralPath $savedLicense) { Move-Item -LiteralPath $savedLicense -Destination $license }
}
$null = Assert-Registration '5.21' $legacy 'LocalMachine'
Assert-FileHash "$legacy\dialogblocks.exe" $originalProgramHash
Assert-FileHash "$legacy\dialogblocks.bin" $originalDataHash

Invoke-Installer $Setup 'update-from-original' -Extra @('/ALLUSERS') -ExpectedLog "Update DialogBlocks 5.21 to $Version"
if ((Assert-Registration $Version $legacy 'LocalMachine') -ne $uninstaller) { throw 'In-place update changed the registered uninstaller' }
& python.exe "$PSScriptRoot\stage-notices.py" windows $legacy --check
if ($LASTEXITCODE -ne 0) { throw 'The update did not replace the original EULA with the current notices' }
Assert-FileHash "$legacy\dialogblocks.exe" $programHash
Assert-FileHash $project $projectHash
Assert-FileHash $settings $settingsHash
Assert-FileHash $template $projectHash

Invoke-Installer $uninstaller 'updated-uninstall'
if ((Test-Path -LiteralPath "$legacy\dialogblocks.exe") -or @(Get-Registrations).Count) {
    throw 'Updated uninstall left a program or uninstall registration behind'
}
Assert-FileHash $project $projectHash
Assert-FileHash $settings $settingsHash
Assert-FileHash $template $projectHash

Invoke-Installer $original 'return-to-original' -Extra @("/DIR=`"$legacy`"")
$null = Assert-Registration '5.21' $legacy 'LocalMachine'
Assert-FileHash "$legacy\dialogblocks.exe" $originalProgramHash
Assert-FileHash $project $projectHash
Assert-FileHash $settings $settingsHash
Assert-FileHash $template $projectHash
'Passed fresh install, repair, downgrade rejection, original 5.21 in-place update, uninstall and return to 5.21.'
