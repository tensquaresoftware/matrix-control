#!/usr/bin/env bash
# Export the Matrix-Control user manuals (Markdown) to working DOCX files next to the Template.
# EN -> Matrix-Control-User-Manual.docx, FR -> Matrix-Control-Manuel-Utilisateur.docx (no overwrite).
# The working DOCX files are gitignored; only Matrix-Control-User-Manual-Template.docx is tracked.
# Usage (from repo root or anywhere):
#   Documentation/Users/Manuals/Export/export-user-manual-docx.sh
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
MANUALS_DIR="$(cd "${SCRIPT_DIR}/.." && pwd)"
TEMPLATE="${SCRIPT_DIR}/Matrix-Control-User-Manual-Template.docx"

if ! command -v pandoc >/dev/null 2>&1; then
  echo "Error: pandoc is not installed or not on PATH. Install it (e.g. 'brew install pandoc') and retry." >&2
  exit 1
fi

export_manual()
{
  local src="$1"
  local out_docx="$2"

  mkdir -p "$(dirname "${out_docx}")"

  pandoc "${src}" \
    --from markdown \
    --to docx \
    --reference-doc="${TEMPLATE}" \
    --resource-path="${MANUALS_DIR}:${MANUALS_DIR}/Screenshots" \
    --syntax-highlighting=none \
    -o "${out_docx}"

  echo "Wrote ${out_docx}"
  ls -lh "${out_docx}"
}

export_manual "${MANUALS_DIR}/Matrix-Control-User-Manual.md" \
  "${SCRIPT_DIR}/Matrix-Control-User-Manual.docx"
export_manual "${MANUALS_DIR}/Matrix-Control-Manuel-Utilisateur.md" \
  "${SCRIPT_DIR}/Matrix-Control-Manuel-Utilisateur.docx"
