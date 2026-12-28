#!/bin/sh
# Installed as /usr/bin/sacrecant. The game writes saves and logs under $APPDATA, so point that
# somewhere writable
here=$(dirname "$(readlink -f "$0")")
if [ -z "${APPDATA:-}" ]; then
    APPDATA=${SNAP_USER_COMMON:-${XDG_DATA_HOME:-$HOME/.local/share}}
fi
export APPDATA
mkdir -p "$APPDATA/sacrecant"
exec "$here/../lib/sacrecant/sacrecant" "$@"
