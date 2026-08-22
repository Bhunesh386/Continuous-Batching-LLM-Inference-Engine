#!/usr/bin/env bash
# docker/entrypoint.sh
# Entrypoint for the dev container: verifies GPU/framework stack, then exec CMD.
set -euo pipefail

echo "=== paged-infer-engine dev container ==="
echo "CUDA version: $(nvcc --version 2>/dev/null | grep release || echo 'nvcc not on PATH')"
nvidia-smi 2>/dev/null || echo "WARNING: nvidia-smi not available (no GPU?)"

python3 - <<'EOF'
import sys
try:
    import torch
    print(f"[OK] PyTorch {torch.__version__}")
    if torch.cuda.is_available():
        n = torch.cuda.device_count()
        for i in range(n):
            name = torch.cuda.get_device_name(i)
            mem  = torch.cuda.get_device_properties(i).total_memory // (1024**3)
            print(f"[OK] GPU {i}: {name} ({mem} GiB)")
        # Trivial kernel launch smoke test
        a = torch.ones(16, device="cuda")
        b = torch.ones(16, device="cuda")
        c = a + b
        torch.cuda.synchronize()
        assert c.sum().item() == 32.0, "CUDA kernel result wrong"
        print("[OK] Trivial CUDA kernel launch passed")
    else:
        print("[WARN] CUDA not available — CPU-only mode")
except ImportError as e:
    print(f"[FAIL] {e}", file=sys.stderr)
    sys.exit(1)

try:
    import triton
    print(f"[OK] Triton {triton.__version__}")
except ImportError:
    print("[WARN] Triton not installed")
EOF

echo "=== stack verification complete ==="
exec "$@"
