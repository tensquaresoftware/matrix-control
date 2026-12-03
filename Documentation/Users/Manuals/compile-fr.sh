#!/usr/bin/env bash
# Compile the French user manual (Typst → PDF).
# Usage (from this directory or repo root):
#   Documentation/Users/Manuals/compile-fr.sh
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
OUT_DIR="${ROOT}/PDF"
OUT="${OUT_DIR}/Matrix-Control-Manuel-Utilisateur.pdf"
SRC="${ROOT}/Source/Matrix-Control-Manuel-Utilisateur.typ"
mkdir -p "${OUT_DIR}"

if ! command -v typst >/dev/null 2>&1; then
  echo "Error: typst is not installed. Try: brew install typst" >&2
  exit 1
fi

typst compile \
  --root "${ROOT}" \
  --font-path "${ROOT}/Fonts" \
  --ignore-system-fonts \
  "${SRC}" \
  "${OUT}"

echo "Wrote ${OUT}"
ls -lh "${OUT}"
