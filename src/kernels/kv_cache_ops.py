"""
src/kernels/kv_cache_ops.py
Phase 2 — Utility operations on the paged KV cache.
FORWARD DECLARATION — Phase 2, not yet implemented.

Will contain:
  - reshape_and_cache(): copy new KV tensors into the correct paged block slot.
  - gather_blocks(): debug/validation helper that compacts paged blocks into a
    contiguous tensor (used only in tests, not in the hot path).
"""

# FORWARD DECLARATION — Phase 2, not yet implemented.
def reshape_and_cache(key, value, k_cache, v_cache, slot_mapping) -> None:
    raise NotImplementedError("reshape_and_cache: Phase 2 — not yet implemented.")


def gather_blocks(k_cache, v_cache, block_table, seq_lens) -> tuple:
    raise NotImplementedError("gather_blocks: Phase 2 — not yet implemented.")
