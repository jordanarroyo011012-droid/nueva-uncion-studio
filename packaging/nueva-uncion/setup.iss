[Setup]
AppId=NuevaUncionStudio-x64
AppName=AirShift Studio
SetupIconFile=..\..\frontend\cmake\windows\obs-studio.ico
AppVersion=33.0.3-preview1
DefaultDirName={localappdata}\Programs\AirShiftStudio
PrivilegesRequired=lowest
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
MinVersion=10.0
OutputBaseFilename=AirShift-Studio-33.0.3-preview1-x64
Compression=lzma2
SolidCompression=yes
UninstallDisplayIcon={app}\bin\64bit\obs64.exe
LicenseFile=..\..\COPYING

[Languages]
Name: "en"; MessagesFile: "compiler:Default.isl"
Name: "es"; MessagesFile: "compiler:Languages\Spanish.isl"

[Files]
Source: "..\..\build_x64\install\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs
Source: "..\..\COPYING"; DestDir: "{app}"
Source: "portable_mode.txt"; DestDir: "{app}"
Source: "disable_updater.txt"; DestDir: "{app}"

[InstallDelete]
Type: files; Name: "{userprograms}\NBS STUDIO.lnk"
Type: files; Name: "{userprograms}\Nueva Unción Studio.lnk"

[Icons]
Name: "{autoprograms}\AirShift Studio"; Filename: "{app}\bin\64bit\obs64.exe"; WorkingDir: "{app}\bin\64bit"
