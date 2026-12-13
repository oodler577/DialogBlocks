[Setup]
AppId={code:InstallId|DialogBlocks}
AppName=DialogBlocks
AppVersion={#PackageVersion}
AppVerName=DialogBlocks {#PackageVersion}
VersionInfoVersion=5.22.0.0
AppPublisher=DialogBlocks maintainers
DefaultDirName={code:InstallDirectory}
DefaultGroupName=DialogBlocks
PrivilegesRequired=lowest
PrivilegesRequiredOverridesAllowed=commandline
UsePreviousAppDir=no
UsePreviousLanguage=no
UninstallDisplayIcon={app}\dialogblocks.exe
LicenseFile={#Stage}\license.txt
Compression=lzma2
SolidCompression=yes

[Files]
Source: "{#Stage}\*"; DestDir: "{app}"; Flags: ignoreversion; BeforeInstall: SavePreviousProgramFile
Source: "{#Stage}\samples\*"; DestDir: "{app}\samples"; Flags: onlyifdoesntexist uninsneveruninstall recursesubdirs createallsubdirs

[Icons]
Name: "{group}\{code:ShortcutName}"; Filename: "{app}\dialogblocks.exe"; WorkingDir: "{app}"

[Code]
const
  ReleaseVersion = '{#PackageVersion}';
  ProductId = 'DialogBlocks';
  UninstallKey = 'Software\Microsoft\Windows\CurrentVersion\Uninstall\';

var
  RegisteredId, RegisteredPath, RegisteredVersion, DetectionError: String;
  RegisteredForAllUsers: Boolean;
  MatchCount, VersionOrder: Integer;
  RecoveryDirectory: String;
  BackedUpFiles: TStringList;
  InstallationSucceeded: Boolean;

function ParseReleaseVersion(Value: String; var Version: Int64;
  var Candidate: Integer): Boolean;
var
  Suffix, Index: Integer;
  CandidateText: String;
begin
  Result := False;
  Candidate := MaxInt;
  Value := Lowercase(Trim(Value));
  Suffix := Pos('-rc', Value);
  if Suffix > 0 then
  begin
    CandidateText := Copy(Value, Suffix + 3, Length(Value));
    for Index := 1 to Length(CandidateText) do
      if (CandidateText[Index] < '0') or (CandidateText[Index] > '9') then
        Exit;
    Candidate := StrToIntDef(CandidateText, 0);
    if (Candidate <= 0) or (Candidate = MaxInt) then
      Exit;
    Value := Copy(Value, 1, Suffix - 1);
  end;
  if (Value = '') or (Pos('.', Value) = 0) or
     (Value[Length(Value)] = '.') or (Pos('..', Value) > 0) then
    Exit;
  Suffix := 0;
  for Index := 1 to Length(Value) do
    if Value[Index] = '.' then
      Suffix := Suffix + 1
    else if (Value[Index] < '0') or (Value[Index] > '9') then
      Exit;
  Result := (Suffix <= 3) and StrToVersion(Value, Version);
end;

function IsInstallPath(const Path: String): Boolean;
begin
  Result := False;
  if Length(Path) < 4 then
    Exit;
  Result := (Pos(Uppercase(Copy(Path, 1, 1)), 'ABCDEFGHIJKLMNOPQRSTUVWXYZ') > 0) and
    (Copy(Path, 2, 2) = ':\') and
    (Length(RemoveBackslashUnlessRoot(ExpandFileName(Path))) > 3);
end;

procedure CheckRegistration(Root: Integer; const Id: String; AllUsers: Boolean);
var
  Key, Path, Version, Scope: String;
begin
  Key := UninstallKey + Id + '_is1';
  if not RegKeyExists(Root, Key) then
    Exit;

  MatchCount := MatchCount + 1;
  Scope := 'current user';
  if AllUsers then
    Scope := 'all users';
  Log('Found DialogBlocks uninstall registration: ' + Id + ' (' + Scope + ').');
  if Root = HKLM64 then
  begin
    DetectionError := 'A 64-bit DialogBlocks installation was found. Use its matching setup program.';
    Exit;
  end;

  if not RegQueryStringValue(Root, Key, 'InstallLocation', Path) or (Path = '') then
    RegQueryStringValue(Root, Key, 'Inno Setup: App Path', Path);
  RegQueryStringValue(Root, Key, 'DisplayVersion', Version);
  if not IsInstallPath(Path) or (Version = '') then
  begin
    DetectionError := 'The DialogBlocks uninstall registration is incomplete. Resolve it in Installed Apps before continuing.';
    Exit;
  end;

  RegisteredId := Id;
  RegisteredPath := RemoveBackslashUnlessRoot(ExpandFileName(Path));
  RegisteredVersion := Version;
  RegisteredForAllUsers := AllUsers;
end;

procedure CheckProduct(const Id: String);
begin
  CheckRegistration(HKCU, Id, False);
  CheckRegistration(HKLM32, Id, True);
  if IsWin64 then
    CheckRegistration(HKLM64, Id, True);
end;

function DetectInstallation: String;
var
  Installed, Offered: Int64;
  InstalledCandidate, OfferedCandidate: Integer;
begin
  MatchCount := 0;
  RegisteredId := '';
  RegisteredPath := '';
  RegisteredVersion := '';
  RegisteredForAllUsers := False;
  DetectionError := '';
  VersionOrder := 0;
  CheckProduct(ProductId);
  CheckProduct('DialogBlocks-CI-5.21');
  CheckProduct('DialogBlocks-CI-5.22');

  Result := DetectionError;
  if MatchCount > 1 then
    Result := 'Multiple DialogBlocks installations are registered. Resolve the conflict in Installed Apps before running Setup.'
  else if (MatchCount = 1) and (Result = '') then
  begin
    if not ParseReleaseVersion(RegisteredVersion, Installed, InstalledCandidate) then
      Result := 'Setup cannot compare the registered DialogBlocks version (' + RegisteredVersion + ').'
    else if not ParseReleaseVersion(ReleaseVersion, Offered, OfferedCandidate) then
      Result := 'Setup cannot identify its own release version.'
    else
    begin
      VersionOrder := ComparePackedVersion(Offered, Installed);
      if VersionOrder = 0 then
        VersionOrder := OfferedCandidate - InstalledCandidate;
      if VersionOrder < 0 then
        Result := 'A newer version of DialogBlocks (' + RegisteredVersion + ') is installed at ' +
          RegisteredPath + '. Uninstall it before deliberately installing an older version.';
    end;
  end;
end;

function InstallId(Param: String): String;
begin
  Result := RegisteredId;
  if Result = '' then
    Result := ProductId;
end;

function InstallDirectory(Param: String): String;
begin
  Result := RegisteredPath;
  if Result = '' then
    Result := ExpandConstant('{autopf}\DialogBlocks');
end;

function ShortcutName(Param: String): String;
begin
  Result := 'DialogBlocks';
  if RegisteredId = 'DialogBlocks-CI-5.21' then
    Result := 'DialogBlocks 5.21'
  else if RegisteredId = 'DialogBlocks-CI-5.22' then
    Result := 'DialogBlocks 5.22';
end;

procedure ExplainBlock(const MessageText: String);
begin
  Log(MessageText);
  if not WizardSilent then
    SuppressibleMsgBox(MessageText, mbError, MB_OK, IDOK);
end;

function InitializeSetup: Boolean;
var
  Problem: String;
  ErrorCode: Integer;
begin
  Result := False;
  Problem := DetectInstallation;
  if Problem <> '' then
  begin
    ExplainBlock(Problem);
    Exit;
  end;
  if (RegisteredId <> '') and (RegisteredForAllUsers <> IsAdminInstallMode) then
  begin
    if RegisteredForAllUsers then
    begin
      Problem := 'DialogBlocks ' + RegisteredVersion + ' is installed for all users at ' +
        RegisteredPath + '. Run Setup with /ALLUSERS to maintain this installation.';
      Log(Problem);
      if not WizardSilent then
        if SuppressibleMsgBox('DialogBlocks ' + RegisteredVersion + ' is installed for all users at:' +
          Chr(13) + Chr(10) + RegisteredPath + Chr(13) + Chr(10) + Chr(13) + Chr(10) +
          'Restart Setup for all users? Windows may ask for administrator approval.',
          mbConfirmation, MB_YESNO, IDNO) = IDYES then
          if not ShellExec('runas', ExpandConstant('{srcexe}'), '/ALLUSERS',
            '', SW_SHOWNORMAL, ewNoWait, ErrorCode) then
            ExplainBlock('Could not restart Setup for all users. ' + SysErrorMessage(ErrorCode));
    end
    else
      ExplainBlock('DialogBlocks is installed for the current user at ' + RegisteredPath +
        '. Run Setup without /ALLUSERS to maintain this installation.');
    Exit;
  end;
  Result := True;
end;

function UpdateReadyMemo(Space, NewLine, MemoUserInfoInfo, MemoDirInfo,
  MemoTypeInfo, MemoComponentsInfo, MemoGroupInfo, MemoTasksInfo: String): String;
var
  Action: String;
begin
  Action := 'Install DialogBlocks ' + ReleaseVersion;
  if RegisteredId <> '' then
    if VersionOrder = 0 then
      Action := 'Repair / Reinstall DialogBlocks ' + ReleaseVersion
    else
      Action := 'Update DialogBlocks ' + RegisteredVersion + ' to ' + ReleaseVersion;
  Result := Action + NewLine + NewLine + MemoDirInfo;
  if MemoGroupInfo <> '' then
    Result := Result + NewLine + NewLine + MemoGroupInfo;
end;

function PrepareToInstall(var NeedsRestart: Boolean): String;
var
  PreviousId, PreviousPath, PreviousVersion, Target: String;
  PreviousScope: Boolean;
begin
  PreviousId := RegisteredId;
  PreviousPath := RegisteredPath;
  PreviousVersion := RegisteredVersion;
  PreviousScope := RegisteredForAllUsers;
  Result := DetectInstallation;
  if Result <> '' then
    Exit;
  if (PreviousId <> RegisteredId) or (CompareText(PreviousPath, RegisteredPath) <> 0) or
     (PreviousVersion <> RegisteredVersion) or (PreviousScope <> RegisteredForAllUsers) then
  begin
    Result := 'The existing DialogBlocks installation changed while Setup was open. Restart Setup.';
    Exit;
  end;

  Target := RemoveBackslashUnlessRoot(ExpandFileName(WizardDirValue));
  if RegisteredId <> '' then
  begin
    if CompareText(Target, RegisteredPath) <> 0 then
      Result := 'This update or repair must use the registered directory: ' + RegisteredPath
    else if VersionOrder = 0 then
      Log('Repair/reinstall DialogBlocks ' + RegisteredVersion + ' at ' + Target)
    else
      Log('Update DialogBlocks ' + RegisteredVersion + ' to ' + ReleaseVersion + ' at ' + Target);
  end
  else if FileExists(AddBackslash(Target) + 'dialogblocks.exe') or
          FileExists(AddBackslash(Target) + 'dialogblocks.bin') then
    Result := 'An unregistered DialogBlocks copy already exists at ' + Target +
      '. Choose a different directory or move that copy before installing.'
  else
    Log('Install DialogBlocks ' + ReleaseVersion + ' at ' + Target);
end;


procedure SavePreviousProgramFile;
var
  Target, Backup: String;
begin
  if RegisteredId = '' then
    Exit;
  Target := ExpandConstant(CurrentFileName);
  if not FileExists(Target) then
    Exit;

  if BackedUpFiles = nil then
  begin
    RecoveryDirectory := AddBackslash(RegisteredPath) + 'DialogBlocks Setup Recovery';
    if DirExists(RecoveryDirectory) or not CreateDir(RecoveryDirectory) then
      RaiseException('Cannot create a backup before updating DialogBlocks: ' + RecoveryDirectory);
    BackedUpFiles := TStringList.Create;
  end;
  Backup := AddBackslash(RecoveryDirectory) + ExtractFileName(Target);
  if not FileCopy(Target, Backup, True) then
    RaiseException('Cannot back up ' + Target + ' before replacing it. Close programs using it and retry.');
  BackedUpFiles.Add(Target);
end;

procedure CurStepChanged(CurStep: TSetupStep);
begin
  if CurStep = ssPostInstall then
    InstallationSucceeded := True;
end;

procedure DeinitializeSetup;
var
  Index: Integer;
  Target, Backup: String;
  RecoveryNeeded: Boolean;
begin
  if BackedUpFiles = nil then
    Exit;
  RecoveryNeeded := False;
  for Index := 0 to BackedUpFiles.Count - 1 do
  begin
    Target := BackedUpFiles[Index];
    Backup := AddBackslash(RecoveryDirectory) + ExtractFileName(Target);
    if InstallationSucceeded or FileCopy(Backup, Target, False) then
    begin
      if not InstallationSucceeded then
        Log('Restored previous program file: ' + Target);
      DeleteFile(Backup);
    end
    else
    begin
      Log('Could not restore ' + Target + ' from ' + Backup);
      RecoveryNeeded := True;
    end;
  end;
  BackedUpFiles.Free;
  if RecoveryNeeded then
    ExplainBlock('Setup did not finish. Some files must be restored from ' + RecoveryDirectory + '.')
  else
    RemoveDir(RecoveryDirectory);
end;
