"""
src/kernels/paged_attention_triton.py
Phase 2 — PagedAttention kernel implemented in Triton.

FORWARD DECLARATION — Phase 2, not yet implemented.

CONTRACT (to be implemented in Phase 2):
  Input:
    q          : [batch, num_heads, head_dim]  (query for current decode step)
    k_cache    : [num_blocks, block_size, num_kv_heads, head_dim]  (paged K cache)
    v_cache    : [num_blocks, block_size, num_kv_heads, head_dim]  (paged V cache)
    block_table: [batch, max_blocks_per_seq]  (logical→physical mapping)
    seq_lens   : [batch]  (number of valid KV tokens per sequence)
    scale      : float    (= 1/sqrt(head_dim))
  Output:
    out        : [batch, num_heads, head_dim]

ALGORITHM SKETCH (Phase 2 will flesh this out):
  - Each Triton program handles one (batch item, head) pair.
  - Iterates over logical blocks in block_table[batch_idx], gathers K/V
    from the non-contiguous physical blocks, computes scaled dot-product
    attention with causal masking, and fuses softmax + weighted sum.
  - No explicit compaction/copy step — the gather happens inside the kernel.

STREAM NOTE (Phase 2 required):
  - This kernel will be launched on a dedicated CUDA stream passed by the
    engine main loop.  It must not rely on the default null stream.
"""

# Imports will be added in Phase 2 when the implementation is written.
# import torch
# import triton
# import triton.language as tl

# FORWARD DECLARATION — Phase 2, not yet implemented.
def paged_attention(
    q,
    k_cache,
    v_cache,
    block_table,
    seq_lens,
    scale: float,
    block_size: int,
) -> "torch.Tensor":
    """
    Phase 2 PagedAttention implementation placeholder.
    Raises NotImplementedError until Phase 2 is complete.
    """
    raise NotImplementedError(
        "paged_attention: Phase 2 — not yet implemented. "
        "See src/kernels/paged_attention_triton.py for the contract."
    )
