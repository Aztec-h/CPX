#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(cd "${SCRIPT_DIR}/.." && pwd)"
BUILD_DIR="${ROOT_DIR}/build"
OUTPUT="${BUILD_DIR}/cpx"

mkdir -p "${BUILD_DIR}"

gcc \
  "${ROOT_DIR}/src/main.c" \
  "${ROOT_DIR}/src/core/convert.c" \
  "${ROOT_DIR}/src/core/detect.c" \
  "${ROOT_DIR}/src/formats/image.c" \
  -o "${OUTPUT}"

echo "Build succeeded: ${OUTPUT}"
