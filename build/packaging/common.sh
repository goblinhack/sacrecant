# Shared by the packaging scripts; source from the top of the repository
set -eu
TOP=$(cd "$(dirname "$0")/../../.." && pwd)
cd "$TOP"
. build/VERSION
DIST="$TOP/dist"
mkdir -p "$DIST"

need() {
    command -v "$1" >/dev/null 2>&1 || { echo "$0: missing tool '$1' ($2)" >&2; exit 1; }
}

need_binary() {
    [ -f "$1" ] || { echo "$0: $1 not found, build the game first with ./RUNME" >&2; exit 1; }
}
