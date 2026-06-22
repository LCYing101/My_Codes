#!/usr/bin/env bash
set -euo pipefail

PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_DIR="$(mktemp -d)"

cleanup() {
    rm -rf "${BUILD_DIR}"
}
trap cleanup EXIT

for src in "${PROJECT_DIR}"/tests/dsx/*.c; do
    name="$(basename "${src}" .c)"
    out="${BUILD_DIR}/${name}"
    gcc -std=c99 -Wall -Wextra -Werror -pedantic -I"${PROJECT_DIR}/include/dsx" "${src}" -o "${out}"
    "${out}"
done

echo "all dsx tests passed"
