#!/usr/bin/env bash
set -euo pipefail

node "$HOME/.vscode/extensions/local.trd-cpp-formatter-1.0.2/formatter.js"
typst compile main.typ
echo "Done -> main.pdf"

#run in terminal: ./format_all.sh