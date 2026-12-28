#!/bin/sh
# Zip the web build for upload to itch.io. Build first with: ./RUNME --web
. "$(dirname "$0")/../common.sh"
need zip "apt install zip"
for f in sacrecant.html sacrecant.js sacrecant.wasm; do need_binary "$f"; done

S="$DIST/web"
rm -rf "$S" "$DIST/sacrecant.zip"
mkdir -p "$S"
cp sacrecant.js sacrecant.wasm "$S/"
# itch.io serves index.html; use a custom page if there is one
if [ -f build/index.html ]; then
    cp build/index.html "$S/index.html"
else
    cp sacrecant.html "$S/index.html"
fi
(cd "$S" && zip -q -9 "$DIST/sacrecant.zip" index.html sacrecant.js sacrecant.wasm)
ls -l "$DIST/sacrecant.zip"
