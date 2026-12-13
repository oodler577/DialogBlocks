[Setup]
AppId=DialogBlocks-CI-5.22
AppName=DialogBlocks 5.22-rc1
AppVersion=5.22-rc1
VersionInfoVersion=5.22.0.0
AppPublisher=DialogBlocks maintainers
DefaultDirName={localappdata}\Programs\DialogBlocks-5.22
DefaultGroupName=DialogBlocks 5.22
PrivilegesRequired=lowest
UninstallDisplayIcon={app}\dialogblocks.exe
LicenseFile={#Stage}\license.txt
Compression=lzma2
SolidCompression=yes

[Files]
Source: "{#Stage}\*"; DestDir: "{app}"; Flags: recursesubdirs createallsubdirs

[Icons]
Name: "{group}\DialogBlocks 5.22"; Filename: "{app}\dialogblocks.exe"; WorkingDir: "{app}"
