#!/usr/bin/env bash
# Export Matrix-Control user manual (Markdown) to a working DOCX next to the Template.
# The working DOCX is gitignored; only Matrix-Control-User-Manual-Template.docx is tracked.
# Usage (from repo root or anywhere):
#   Documentation/Users/Manuals/Export/export-user-manual-docx.sh
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
MANUALS_DIR="$(cd "${SCRIPT_DIR}/.." && pwd)"
SRC="${MANUALS_DIR}/Matrix-Control-Manuel-Utilisateur.md"
TEMPLATE="${SCRIPT_DIR}/Matrix-Control-User-Manual-Template.docx"
OUT_DOCX="${SCRIPT_DIR}/Matrix-Control-User-Manual.docx"

mkdir -p "$(dirname "${OUT_DOCX}")"

pandoc "${SRC}" \
  --from markdown \
  --to docx \
  --reference-doc="${TEMPLATE}" \
  --resource-path="${MANUALS_DIR}:${MANUALS_DIR}/Screenshots" \
  --syntax-highlighting=none \
  -o "${OUT_DOCX}"

echo "Wrote ${OUT_DOCX}"
ls -lh "${OUT_DOCX}"
