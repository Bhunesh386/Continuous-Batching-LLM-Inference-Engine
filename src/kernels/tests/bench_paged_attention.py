"""
src/kernels/tests/bench_paged_attention.py
Phase 2 — Benchmark comparing custom PagedAttention kernel vs. naive baseline.
FORWARD DECLARATION — Phase 2 benchmarks, not yet implemented.

Will measure:
  - Throughput (tokens/sec) of custom kernel vs. gather-then-contiguous-attn baseline.
  - Kernel launch overhead at small batch sizes.
  - Memory-bandwidth-bound vs. compute-bound regime identification.
"""

import sys


def main() -> None:
    print("bench_paged_attention: Phase 2 — not yet implemented.", file=sys.stderr)
    sys.exit(0)


if __name__ == "__main__":
    main()
