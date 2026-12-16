#!/usr/bin/env bash
set -e

mkdir -p codes

find ../BRACU/content -type f -name "*.h" | while read -r src; do
    base=$(basename "$src" .h)
    dest="codes/${base}.cpp"
    sed '/^#pragma once/d' "$src" > "$dest"
    echo "Synced: $dest"
done