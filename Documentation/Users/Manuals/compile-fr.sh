#!/usr/bin/env bash
# Compile the French user manual (Typst → PDF).
# Usage (from this directory or repo root):
#   Documentation/Users/Manuals/compile-fr.sh
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "${ROOT}/../../.." && pwd)"
OUT_DIR="${ROOT}/PDF"
OUT="${OUT_DIR}/Matrix-Control-Manuel-Utilisateur.pdf"
SRC="${ROOT}/Source/Matrix-Control-Manuel-Utilisateur.typ"
CMAKE_LISTS="${REPO_ROOT}/CMakeLists.txt"
mkdir -p "${OUT_DIR}"

if ! command -v typst >/dev/null 2>&1; then
  echo "Error: typst is not installed. Try: brew install typst" >&2
  exit 1
fi

# Same display string as PluginVersion: CMake VERSION + optional -PRERELEASE_SUFFIX.
PRODUCT_VERSION="$(
  sed -n 's/^project(Matrix-Control VERSION \([^ )]*\).*/\1/p' "${CMAKE_LISTS}" | head -n1
)"
PRERELEASE_SUFFIX="$(
  sed -n 's/^set(MATRIX_CONTROL_PRERELEASE_SUFFIX "\([^"]*\)".*/\1/p' "${CMAKE_LISTS}" | head -n1
)"
if [[ -z "${PRODUCT_VERSION}" ]]; then
  echo "Error: could not read project(Matrix-Control VERSION …) from ${CMAKE_LISTS}" >&2
  exit 1
fi
if [[ -n "${PRERELEASE_SUFFIX}" ]]; then
  PRODUCT_VERSION="${PRODUCT_VERSION}-${PRERELEASE_SUFFIX}"
fi
REVISION_DATE="$(date +%d/%m/%Y)"

typst compile \
  --root "${ROOT}" \
  --font-path "${ROOT}/Fonts" \
  --ignore-system-fonts \
  --input "product-version=${PRODUCT_VERSION}" \
  --input "revision-date=${REVISION_DATE}" \
  "${SRC}" \
  "${OUT}"

echo "Wrote ${OUT} (product ${PRODUCT_VERSION}, revision ${REVISION_DATE})"
ls -lh "${OUT}"
