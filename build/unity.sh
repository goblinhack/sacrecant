#!/bin/sh
#
# Group many small .cpp files into a few "unity" files, so shared headers are
# processed once per group rather than once per file.
#
# Run from src/. Usage: unity.sh <dir> <out-dir> <files-per-group>
#
dir=$1
out=$2
batch=$3

mkdir -p "$out"
rm -f "$out/unity_$dir"_*.tmp

# Boss and spell files reuse the same file-scope names, so they are compiled one by one
list() {
    find "$dir" -name '*.cpp' ! -path 'things/boss/*' ! -path 'things/spells/*'
}

list | LC_ALL=C sort | awk -v out="$out/unity_$dir" -v n="$batch" '
    { f = sprintf("%s_%03d.tmp", out, int((NR - 1) / n)); printf "#include \"%s\"\n", $0 > f }'

# Only touch files whose contents changed, to keep incremental builds working
for tmp in "$out/unity_$dir"_*.tmp; do
    cpp=${tmp%.tmp}.cpp
    # (no cmp here, as a bare MSYS2 install may not have diffutils)
    if [ -f "$cpp" ] && [ "$(cat "$tmp")" = "$(cat "$cpp")" ]; then
        rm "$tmp"
    else
        mv "$tmp" "$cpp"
    fi
done

# Remove groups left over from deleted files
count=$(list | wc -l)
groups=$(((count + batch - 1) / batch))
for cpp in "$out/unity_$dir"_*.cpp; do
    i=${cpp##*_}
    i=${i%.cpp}
    if [ "$(expr "$i" + 0)" -ge "$groups" ]; then
        rm -f "$cpp" "${cpp%.cpp}".[od]
    fi
done
