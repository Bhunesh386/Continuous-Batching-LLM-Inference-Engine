#!/usr/bin/env bash
# scripts/build.sh
# Configure and build the C++/CUDA core.
# Usage: bash scripts/build.sh [--debug|--release] [--clean]
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_TYPE="Debug"
CLEAN=0

for arg in "$@"; do
    case $arg in
        --debug)   BUILD_TYPE="Debug" ;;
        --release) BUILD_TYPE="Release" ;;
        --clean)   CLEAN=1 ;;
        *) echo "Unknown arg: $arg" >&2; exit 1 ;;
    esac
done

BUILD_DIR="${ROOT_DIR}/build"

if [ "${CLEAN}" -eq 1 ] && [ -d "${BUILD_DIR}" ]; then
    echo "[build.sh] Cleaning ${BUILD_DIR}"
    rm -rf "${BUILD_DIR}"
fi

echo "[build.sh] Configuring (BUILD_TYPE=${BUILD_TYPE})"
cmake -B "${BUILD_DIR}" -S "${ROOT_DIR}" \
    -DCMAKE_BUILD_TYPE="${BUILD_TYPE}" \
    -GNinja

echo "[build.sh] Building"
cmake --build "${BUILD_DIR}" --parallel "$(nproc)"

echo "[build.sh] Done. Binaries in ${BUILD_DIR}"

# Generate gRPC Python stubs from proto (idempotent)
PROTO_OUT_DIR="${ROOT_DIR}/src/paged_infer_engine/serving/proto"
mkdir -p "${PROTO_OUT_DIR}"
touch "${PROTO_OUT_DIR}/__init__.py"
python -m grpc_tools.protoc \
    -I "${ROOT_DIR}/proto" \
    --python_out="${PROTO_OUT_DIR}" \
    --grpc_python_out="${PROTO_OUT_DIR}" \
    "${ROOT_DIR}/proto/inference.proto" 2>/dev/null \
    && echo "[build.sh] gRPC stubs generated in ${PROTO_OUT_DIR}" \
    || echo "[build.sh] WARNING: grpc_tools not available; proto stubs not generated"
