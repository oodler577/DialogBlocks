[Setup]
AppId=DialogBlocks-CI-5.21
AppName=DialogBlocks 5.21
AppVersion=5.21
AppPublisher=Anthemion Software
DefaultDirName={localappdata}\Programs\DialogBlocks-5.21
DefaultGroupName=DialogBlocks 5.21
PrivilegesRequired=lowest
UninstallDisplayIcon={app}\dialogblocks.exe
LicenseFile={#Stage}\license.txt
Compression=lzma2
SolidCompression=yes

[Files]
Source: "{#Stage}\*"; DestDir: "{app}"; Flags: recursesubdirs createallsubdirs

[Icons]
Name: "{group}\DialogBlocks 5.21"; Filename: "{app}\dialogblocks.exe"; WorkingDir: "{app}"
