#!/bin/sh
. "$(dirname "$0")/../common.sh"
need snapcraft "snap install snapcraft --classic"
sh build/packaging/linux/stage.sh
snapcraft pack --output "$DIST/sacrecant_${MYVER}_$(dpkg --print-architecture).snap"
