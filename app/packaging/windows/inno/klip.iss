; KLIP Video Editor - Inno Setup installer script
; Based on Olive Video Editor by the Olive Team. Modified by Utkarsh, 2026. GPL-3.0.
;
; Build with make-installer.bat (stages the files, then runs ISCC on this script), or by hand:
;   ISCC.exe /DStageDir=<folder with klip.exe and its DLLs> /DOutDir=<output folder> klip.iss

#ifndef AppVersion
  #define AppVersion "0.2.0"
#endif
#ifndef StageDir
  #define StageDir "..\..\..\..\..\dist\klip"
#endif
#ifndef OutDir
  #define OutDir "..\..\..\..\..\dist"
#endif

#define AppName "KLIP Video Editor"
#define AppExe "klip.exe"

[Setup]
; Keep this AppId forever: Windows uses it to recognise upgrades of the same app
AppId={{6B1F2C3E-8A47-4D2B-9E61-4C1A7F0B5D92}
AppName={#AppName}
AppVersion={#AppVersion}
AppVerName={#AppName} {#AppVersion}
AppPublisher=Utkarsh
AppCopyright=Copyright (C) 2018-2022 Olive Team, (C) 2026 Utkarsh. GPL-3.0
AppComments=Based on Olive Video Editor by the Olive Team
DefaultDirName={autopf}\{#AppName}
DefaultGroupName={#AppName}
UninstallDisplayIcon={app}\{#AppExe}
UninstallDisplayName={#AppName}
LicenseFile=..\..\..\..\LICENSE
SetupIconFile=..\olive.ico
OutputDir={#OutDir}
OutputBaseFilename=KLIP-Video-Editor-Setup-{#AppVersion}
Compression=lzma2/max
SolidCompression=yes
WizardStyle=modern
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
; Install for everyone (needs admin) or just the current user, the user's choice
PrivilegesRequired=admin
PrivilegesRequiredOverridesAllowed=dialog
ChangesAssociations=yes
DisableProgramGroupPage=yes

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"
Name: "assocove"; Description: "Open KLIP project files (.ove) with {#AppName}"; GroupDescription: "File associations:"

[Files]
Source: "{#StageDir}\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{autoprograms}\{#AppName}"; Filename: "{app}\{#AppExe}"
Name: "{autodesktop}\{#AppName}"; Filename: "{app}\{#AppExe}"; Tasks: desktopicon

[Registry]
; .ove project files (icon 1 in klip.exe is the project-file icon)
Root: HKA; Subkey: "Software\Classes\.ove"; ValueType: string; ValueName: ""; ValueData: "KLIPVideoEditor.Project"; Flags: uninsdeletevalue; Tasks: assocove
Root: HKA; Subkey: "Software\Classes\.ove"; ValueType: string; ValueName: "Content Type"; ValueData: "application/vnd.olive-project"; Flags: uninsdeletevalue; Tasks: assocove
Root: HKA; Subkey: "Software\Classes\KLIPVideoEditor.Project"; ValueType: string; ValueName: ""; ValueData: "KLIP project"; Flags: uninsdeletekey; Tasks: assocove
Root: HKA; Subkey: "Software\Classes\KLIPVideoEditor.Project\DefaultIcon"; ValueType: string; ValueName: ""; ValueData: "{app}\{#AppExe},1"; Tasks: assocove
Root: HKA; Subkey: "Software\Classes\KLIPVideoEditor.Project\shell\open\command"; ValueType: string; ValueName: ""; ValueData: """{app}\{#AppExe}"" ""%1"""; Tasks: assocove

[Run]
Filename: "{app}\{#AppExe}"; Description: "{cm:LaunchProgram,{#AppName}}"; Flags: nowait postinstall skipifsilent
