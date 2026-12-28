#!/bin/sh
. "$(dirname "$0")/../common.sh"
need dpkg-deb "apt install dpkg"
need dpkg-shlibdeps "apt install dpkg-dev"
sh build/packaging/linux/stage.sh

ARCH=$(dpkg --print-architecture)
ROOT="$DIST/deb"
rm -rf "$ROOT"
cp -a "$DIST/stage" "$ROOT"
mkdir -p "$ROOT/DEBIAN"

# Work out library dependencies from the binary; dpkg-shlibdeps wants a debian/control to exist
TMP=$(mktemp -d)
mkdir "$TMP/debian"
printf 'Source: sacrecant\n\nPackage: sacrecant\nArchitecture: any\n' > "$TMP/debian/control"
DEPS=$(cd "$TMP" && dpkg-shlibdeps -O "$ROOT/usr/lib/sacrecant/sacrecant" | sed 's/^shlibs:Depends=//')
rm -rf "$TMP"

cat > "$ROOT/DEBIAN/control" <<CONTROL
Package: sacrecant
Version: $MYVER
Section: games
Priority: optional
Architecture: $ARCH
Depends: $DEPS
Maintainer: goblinhack <goblinhack@gmail.com>
Homepage: https://github.com/goblinhack/sacrecant
Description: Sacrecant roguelike dungeon game
CONTROL

dpkg-deb --root-owner-group --build "$ROOT" "$DIST/sacrecant_${MYVER}_${ARCH}.deb"
