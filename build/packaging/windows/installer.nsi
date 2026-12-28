; Built by installer.sh, which passes VERSION, STAGE, ICON and OUTFILE
Unicode true
!include "MUI2.nsh"

Name "Sacrecant"
OutFile "${OUTFILE}"
InstallDir "$PROGRAMFILES64\Sacrecant"
InstallDirRegKey HKLM "Software\Sacrecant" "InstallDir"
RequestExecutionLevel admin
SetCompressor /SOLID lzma

!define UNINST "Software\Microsoft\Windows\CurrentVersion\Uninstall\Sacrecant"
!define MUI_ICON "${ICON}"
!insertmacro MUI_PAGE_LICENSE "${STAGE}\LICENSE.txt"
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_LANGUAGE "English"

Section "Install"
  SetRegView 64
  SetOutPath "$INSTDIR"
  File /r "${STAGE}\*.*"
  WriteUninstaller "$INSTDIR\uninstall.exe"
  CreateShortcut "$SMPROGRAMS\Sacrecant.lnk" "$INSTDIR\sacrecant.exe" "" "$INSTDIR\sacrecant.ico"
  CreateShortcut "$DESKTOP\Sacrecant.lnk" "$INSTDIR\sacrecant.exe" "" "$INSTDIR\sacrecant.ico"
  WriteRegStr HKLM "Software\Sacrecant" "InstallDir" "$INSTDIR"
  WriteRegStr HKLM "${UNINST}" "DisplayName" "Sacrecant"
  WriteRegStr HKLM "${UNINST}" "DisplayVersion" "${VERSION}"
  WriteRegStr HKLM "${UNINST}" "UninstallString" '"$INSTDIR\uninstall.exe"'
SectionEnd

Section "Uninstall"
  SetRegView 64
  Delete "$SMPROGRAMS\Sacrecant.lnk"
  Delete "$DESKTOP\Sacrecant.lnk"
  Delete "$INSTDIR\*.dll"
  Delete "$INSTDIR\sacrecant.exe"
  Delete "$INSTDIR\sacrecant.ico"
  Delete "$INSTDIR\LICENSE.txt"
  Delete "$INSTDIR\uninstall.exe"
  RMDir "$INSTDIR"
  DeleteRegKey HKLM "${UNINST}"
  DeleteRegKey HKLM "Software\Sacrecant"
SectionEnd
