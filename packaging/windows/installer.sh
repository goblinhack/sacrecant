#!/bin/sh
# Make the Windows installer. Run from the MSYS2 shell the game was built in.
. "$(dirname "$0")/../common.sh"
need makensis "pacman -S \$MINGW_PACKAGE_PREFIX-nsis"
need ldd "part of MSYS2"
need_binary sacrecant.exe

S="$DIST/win"
rm -rf "$S"
mkdir -p "$S"
cp sacrecant.exe "$S/"
strip "$S/sacrecant.exe"
cp build/windows/sacrecant.ico "$S/"
cp LICENSE "$S/LICENSE.txt"

# Every DLL that comes from the MSYS2 toolchain rather than from Windows
ldd sacrecant.exe | awk '$3 ~ /^\/(ucrt64|mingw64|clang64)\// { print $3 }' | while read -r dll; do
    cp "$dll" "$S/"
done

# sdl2-compat loads SDL3 at run time, so ldd does not list it
if [ -f "${MINGW_PREFIX:-/ucrt64}/bin/SDL3.dll" ]; then
    cp "${MINGW_PREFIX:-/ucrt64}/bin/SDL3.dll" "$S/"
fi

winpath() { if command -v cygpath >/dev/null 2>&1; then cygpath -w "$1"; else echo "$1"; fi; }
makensis -V2 "-DVERSION=$MYVER" "-DSTAGE=$(winpath "$S")" "-DICON=$(winpath "$S/sacrecant.ico")" \
    "-DOUTFILE=$(winpath "$DIST/sacrecant-$MYVER-installer.exe")" packaging/windows/installer.nsi
