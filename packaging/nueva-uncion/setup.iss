[Setup]
AppId=NuevaUncionStudio-x64
AppName=AirShift Studio
AppPublisher=AirShift Studio
VersionInfoVersion=33.0.3.2
VersionInfoDescription=AirShift Studio Setup
WizardStyle=modern
UsePreviousAppDir=yes
Uninstallable=yes
SetupIconFile=..\..\frontend\cmake\windows\obs-studio.ico
AppVersion=33.0.3-preview2
DefaultDirName={localappdata}\Programs\AirShiftStudio
PrivilegesRequired=lowest
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
MinVersion=10.0
OutputBaseFilename=AirShift-Studio-Setup-x64
Compression=lzma2
SolidCompression=yes
UninstallDisplayIcon={app}\bin\64bit\AirShift Studio.exe
LicenseFile=..\..\COPYING

[Languages]
Name: "en"; MessagesFile: "compiler:Default.isl"
Name: "es"; MessagesFile: "compiler:Languages\Spanish.isl"

[Files]
Source: "..\..\build_x64\install\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs

[InstallDelete]
Type: files; Name: "{app}\bin\64bit\obs64.exe"
Type: files; Name: "{app}\AirShift Studio.cmd"
Type: files; Name: "{userprograms}\NBS STUDIO.lnk"
Type: files; Name: "{userprograms}\Nueva Unción Studio.lnk"

[Icons]
Name: "{autoprograms}\AirShift Studio"; Filename: "{app}\bin\64bit\AirShift Studio.exe"; WorkingDir: "{app}\bin\64bit"
Name: "{userdesktop}\AirShift Studio"; Filename: "{app}\bin\64bit\AirShift Studio.exe"; WorkingDir: "{app}\bin\64bit"

[Run]
Filename: "{app}\bin\64bit\AirShift Studio.exe"; WorkingDir: "{app}\bin\64bit"; Description: "{cm:LaunchProgram,AirShift Studio}"; Flags: nowait postinstall skipifsilent
