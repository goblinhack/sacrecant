#!/bin/sh
# Build dist/sacrecant-<version>.flatpak
. "$(dirname "$0")/../common.sh"
ID=io.github.goblinhack.sacrecant
need flatpak "it is preinstalled on Bazzite"

if command -v flatpak-builder >/dev/null 2>&1; then
    BUILDER=flatpak-builder
elif flatpak info org.flatpak.Builder >/dev/null 2>&1; then
    BUILDER="flatpak run org.flatpak.Builder"
else
    echo "$0: install the builder with: flatpak install --user flathub org.flatpak.Builder" >&2
    exit 1
fi

flatpak remote-add --user --if-not-exists flathub https://dl.flathub.org/repo/flathub.flatpakrepo
$BUILDER --user --force-clean --install-deps-from=flathub --repo="$DIST/flatpak-repo" \
    "$DIST/flatpak-build" "build/packaging/flatpak/$ID.yml"
flatpak build-bundle --runtime-repo=https://dl.flathub.org/repo/flathub.flatpakrepo \
    "$DIST/flatpak-repo" "$DIST/sacrecant-$MYVER-$(uname -m).flatpak" "$ID"
