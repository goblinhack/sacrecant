#!/bin/sh
# Make Sacrecant.app with its libraries inside, and wrap it in a .dmg. Run on macOS.
. "$(dirname "$0")/../common.sh"
[ "$(uname)" = Darwin ] || { echo "$0: must be run on macOS" >&2; exit 1; }
need dylibbundler "brew install dylibbundler"
need_binary sacrecant

APP="$DIST/dmg/Sacrecant.app"
C="$APP/Contents"
rm -rf "$DIST/dmg"
mkdir -p "$C/MacOS" "$C/Resources" "$C/Frameworks"
cp sacrecant "$C/MacOS/sacrecant-bin"

# Finder starts apps in /, so give the game somewhere to write
cat > "$C/MacOS/sacrecant" <<'LAUNCH'
#!/bin/sh
here=$(cd "$(dirname "$0")" && pwd)
APPDATA="$HOME/Library/Application Support"
export APPDATA
mkdir -p "$APPDATA/sacrecant"
cd "$APPDATA"
exec "$here/sacrecant-bin" "$@"
LAUNCH
chmod +x "$C/MacOS/sacrecant"

dylibbundler -cd -of -b -x "$C/MacOS/sacrecant-bin" -d "$C/Frameworks" -p @executable_path/../Frameworks/

# Homebrew's sdl2 may be sdl2-compat, which loads SDL3 at run time where dylibbundler cannot see it
if otool -L "$C/Frameworks"/libSDL2-2*.dylib >/dev/null 2>&1 && SDL3=$(brew --prefix sdl3 2>/dev/null) && [ -f "$SDL3/lib/libSDL3.0.dylib" ]; then
    cp -f "$SDL3/lib/libSDL3.0.dylib" "$C/Frameworks/"
    ln -sf libSDL3.0.dylib "$C/Frameworks/libSDL3.dylib"
fi

ICONS="$DIST/dmg/icon.iconset"
mkdir "$ICONS"
for s in 16 32 128 256; do
    sips -z $s $s build/packaging/sacrecant.png --out "$ICONS/icon_${s}x${s}.png" >/dev/null
done
iconutil -c icns "$ICONS" -o "$C/Resources/sacrecant.icns"
rm -rf "$ICONS"

cat > "$C/Info.plist" <<PLIST
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0"><dict>
  <key>CFBundleName</key><string>Sacrecant</string>
  <key>CFBundleIdentifier</key><string>com.goblinhack.sacrecant</string>
  <key>CFBundleExecutable</key><string>sacrecant</string>
  <key>CFBundleIconFile</key><string>sacrecant</string>
  <key>CFBundlePackageType</key><string>APPL</string>
  <key>CFBundleShortVersionString</key><string>$MYVER</string>
  <key>CFBundleVersion</key><string>$MYVER</string>
  <key>NSHighResolutionCapable</key><true/>
</dict></plist>
PLIST

# Ad-hoc signature, needed to run on Apple silicon. Not a substitute for notarisation.
codesign --force --deep --sign - "$APP"
ln -s /Applications "$DIST/dmg/Applications"
hdiutil create -volname Sacrecant -srcfolder "$DIST/dmg" -ov -format UDZO "$DIST/Sacrecant-$MYVER-$(uname -m).dmg"
