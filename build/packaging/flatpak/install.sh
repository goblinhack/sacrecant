#!/bin/sh
# Copy the built game into the flatpak; run from the top of the source tree
set -eu
P=$1
ID=io.github.goblinhack.sacrecant
install -D -m 755 sacrecant "$P/lib/sacrecant/sacrecant"
install -D -m 755 build/packaging/linux/launcher.sh "$P/bin/sacrecant"
install -D -m 644 build/packaging/linux/sacrecant.desktop "$P/share/applications/$ID.desktop"
sed -i "s/^Icon=.*/Icon=$ID/" "$P/share/applications/$ID.desktop"
install -D -m 644 build/packaging/sacrecant.png "$P/share/icons/hicolor/256x256/apps/$ID.png"
install -D -m 644 build/packaging/flatpak/$ID.metainfo.xml "$P/share/metainfo/$ID.metainfo.xml"
install -D -m 644 LICENSE "$P/share/licenses/$ID/LICENSE"
