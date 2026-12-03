#!/usr/bin/env bash
# Export Matrix-Control user manuals (Markdown) to working DOCX via Pandoc + reference.docx.
# EN -> Matrix-Control-User-Manual.docx
# FR -> Matrix-Control-Manuel-Utilisateur.docx
#
# Usage (from repo root or anywhere):
#   Documentation/Users/Manuals/Export/export-user-manual-docx.sh        # both
#   Documentation/Users/Manuals/Export/export-user-manual-docx.sh fr     # French only
#   Documentation/Users/Manuals/Export/export-user-manual-docx.sh en     # English only
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
MANUALS_DIR="$(cd "${SCRIPT_DIR}/.." && pwd)"
REFERENCE_DOC="${SCRIPT_DIR}/reference.docx"
LANG_FILTER="${1:-both}"

if ! command -v pandoc >/dev/null 2>&1; then
  echo "Error: pandoc is not installed or not on PATH. Install it (e.g. 'brew install pandoc') and retry." >&2
  exit 1
fi

if [[ ! -f "${REFERENCE_DOC}" ]]; then
  echo "Error: missing Pandoc reference document: ${REFERENCE_DOC}" >&2
  exit 1
fi

# Build a temporary Markdown for Pandoc:
# - drop the Markdown TOC (Word will own the TOC)
# - drop the leading H1 document title (mapped to Title / Subtitle via -M)
prepare_markdown()
{
  local src="$1"
  local dest="$2"
  python3 - "$src" "$dest" <<'PY'
import re
import sys
from pathlib import Path

src = Path(sys.argv[1])
dest = Path(sys.argv[2])
text = src.read_text(encoding="utf-8")

# Strip YAML front matter (Pandoc metadata comes from -M flags).
if text.startswith("---"):
    end = text.find("\n---", 3)
    if end != -1:
        text = text[end + 4 :].lstrip("\n")

lines = text.splitlines(keepends=True)
out: list[str] = []
i = 0
skipped_leading_h1 = False
while i < len(lines):
    line = lines[i]
    # Drop Markdown TOC blocks (FR Sommaire / EN Contents).
    if re.match(r"^##\s+(Sommaire|Contents)\s*$", line):
        i += 1
        while i < len(lines):
            nxt = lines[i]
            if re.match(r"^#\s+", nxt) and not nxt.startswith("##"):
                break
            if re.match(r"^##\s+", nxt) and not re.match(r"^##\s+(Sommaire|Contents)\s*$", nxt):
                break
            i += 1
        continue
    # Drop the first ATX H1 (document title line).
    if not skipped_leading_h1 and re.match(r"^#\s+", line) and not line.startswith("##"):
        skipped_leading_h1 = True
        i += 1
        # Drop one blank line after the title if present.
        if i < len(lines) and lines[i].strip() == "":
            i += 1
        continue
    out.append(line)
    i += 1

dest.write_text("".join(out), encoding="utf-8")
PY
}

export_manual()
{
  local src="$1"
  local out_docx="$2"
  local title="$3"
  local subtitle="$4"
  local tmp_md
  tmp_md="$(mktemp -t matrix-control-manual.XXXXXX.md)"

  prepare_markdown "${src}" "${tmp_md}"

  pandoc "${tmp_md}" \
    --from markdown \
    --to docx \
    --reference-doc="${REFERENCE_DOC}" \
    --resource-path="${MANUALS_DIR}:${MANUALS_DIR}/Screenshots" \
    --syntax-highlighting=none \
    -M "title=${title}" \
    -M "subtitle=${subtitle}" \
    -o "${out_docx}"

  rm -f "${tmp_md}"

  # Remap Pandoc styleIds onto Word FR styles that survive save/reopen:
  # - ImageCaption -> Lgende (UI: Légende; accent OK, styleId has no accent)
  # - BlockText    -> Textemisenavant (UI: Texte mis en avant; Word renames Block Text)
  python3 - "${out_docx}" <<'PY'
import sys
import zipfile
from pathlib import Path

docx = Path(sys.argv[1])
with zipfile.ZipFile(docx, "r") as zin:
    parts = {name: zin.read(name) for name in zin.namelist()}

xml = parts["word/document.xml"].decode("utf-8")
replacements = (
    ('w:val="ImageCaption"', 'w:val="Lgende"', "ImageCaption -> Lgende (Légende)"),
    ('w:val="BlockText"', 'w:val="Textemisenavant"', "BlockText -> Textemisenavant"),
)
notes = []
updated = xml
for old, new, label in replacements:
    if old in updated:
        updated = updated.replace(old, new)
        notes.append(label)
    else:
        notes.append(f"skip {label} (not found)")

if updated != xml:
    parts["word/document.xml"] = updated.encode("utf-8")
    tmp = docx.with_suffix(".docx.tmp")
    with zipfile.ZipFile(tmp, "w", compression=zipfile.ZIP_DEFLATED) as zout:
        for name, data in parts.items():
            zout.writestr(name, data)
    tmp.replace(docx)

for note in notes:
    print(note)
PY

  echo "Wrote ${out_docx}"
  ls -lh "${out_docx}"
}

case "${LANG_FILTER}" in
  both)
    export_manual \
      "${MANUALS_DIR}/Matrix-Control-Manuel-Utilisateur.md" \
      "${SCRIPT_DIR}/Matrix-Control-Manuel-Utilisateur.docx" \
      "MATRIX-CONTROL" \
      "Manuel Utilisateur"
    export_manual \
      "${MANUALS_DIR}/Matrix-Control-User-Manual.md" \
      "${SCRIPT_DIR}/Matrix-Control-User-Manual.docx" \
      "MATRIX-CONTROL" \
      "User Manual"
    ;;
  fr|FR)
    export_manual \
      "${MANUALS_DIR}/Matrix-Control-Manuel-Utilisateur.md" \
      "${SCRIPT_DIR}/Matrix-Control-Manuel-Utilisateur.docx" \
      "MATRIX-CONTROL" \
      "Manuel Utilisateur"
    ;;
  en|EN)
    export_manual \
      "${MANUALS_DIR}/Matrix-Control-User-Manual.md" \
      "${SCRIPT_DIR}/Matrix-Control-User-Manual.docx" \
      "MATRIX-CONTROL" \
      "User Manual"
    ;;
  *)
    echo "Usage: $0 [both|fr|en]" >&2
    exit 1
    ;;
esac
