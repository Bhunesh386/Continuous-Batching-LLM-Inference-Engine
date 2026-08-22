#!/usr/bin/env bash
# scripts/run_unit_tests.sh
# Run all unit tests (C++ via CTest + Python via pytest).
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_DIR="${ROOT_DIR}/build"
FAILED=0

echo "=== C++ Unit Tests (CTest) ==="
if [ -d "${BUILD_DIR}" ]; then
    cmake --build "${BUILD_DIR}" --parallel "$(nproc)" --target all 2>/dev/null || true
    ctest --test-dir "${BUILD_DIR}" --output-on-failure --parallel "$(nproc)" \
        || { echo "[FAIL] C++ unit tests failed"; FAILED=1; }
else
    echo "[WARN] Build directory not found — run scripts/build.sh first"
    FAILED=1
fi

echo ""
echo "=== Python Unit Tests (pytest) ==="
python -m pytest "${ROOT_DIR}/src" "${ROOT_DIR}/tests" \
    -v --tb=short --ignore="${ROOT_DIR}/bench" \
    || { echo "[FAIL] Python unit tests failed"; FAILED=1; }

echo ""
if [ "${FAILED}" -eq 0 ]; then
    echo "=== ALL TESTS PASSED ==="
else
    echo "=== SOME TESTS FAILED ==="
    exit 1
fi
