"""
src/telemetry/fragmentation_tracker.py
Phase 5 — Tracks KV-cache block fragmentation over time.
FORWARD DECLARATION — Phase 5, not yet implemented.

Fragmentation is defined here at the sequence level:
  fragmentation_ratio = 1 - (utilized_tokens / allocated_blocks × block_size_tokens)
i.e., the fraction of allocated block space that is wasted by partially-filled
last blocks and by preempted sequences that still hold blocks.
"""

# FORWARD DECLARATION — Phase 5, not yet implemented.
class FragmentationTracker:
    def __init__(self, block_size_tokens: int, total_blocks: int):
        raise NotImplementedError("FragmentationTracker: Phase 5 — not yet implemented.")

    def update(self, active_requests) -> float:
        """Compute and return current fragmentation ratio."""
        raise NotImplementedError
