#!/bin/sh
# usage: sh tools/test_build.sh <output folder>   (from the repo root)
# linux build + only the assets the code uses (same grep as "make win"), without settings.conf

OUT="$1"
if [ -z "$OUT" ]; then
    echo "usage: sh tools/test_build.sh <output folder>"
    exit 1
fi

make -B PREFIX="$HOME/.local" || exit 1

mkdir -p "$OUT"
cp build/game "$OUT/"

# every "assets/..." path written in the code, one per line
# (some names have spaces, so no make word lists here)
grep -rhoE '"assets/[^"]+"' src include | tr -d '"' | sort -u | while IFS= read -r asset; do
    mkdir -p "$OUT/$(dirname "$asset")"
    cp "$asset" "$OUT/$asset" || exit 1
done
