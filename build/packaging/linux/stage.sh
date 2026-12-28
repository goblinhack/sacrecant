#!/bin/sh
# Lay out the installed files in dist/stage, used by both the .deb and the snap
. "$(dirname "$0")/../common.sh"
need_binary sacrecant
S="$DIST/stage"
rm -rf "$S"
install -D -m 755 sacrecant "$S/usr/lib/sacrecant/sacrecant"
strip "$S/usr/lib/sacrecant/sacrecant"
install -D -m 755 build/packaging/linux/launcher.sh "$S/usr/bin/sacrecant"
install -D -m 644 build/packaging/linux/sacrecant.desktop "$S/usr/share/applications/sacrecant.desktop"
install -D -m 644 build/packaging/sacrecant.png "$S/usr/share/icons/hicolor/256x256/apps/sacrecant.png"
install -D -m 644 LICENSE "$S/usr/share/doc/sacrecant/copyright"
