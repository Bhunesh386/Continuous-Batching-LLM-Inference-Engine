"""
src/speculative/rejection_sampler.py
Phase 4 — Token-by-token rejection sampling for speculative decoding.

FORWARD DECLARATION — Phase 4, not yet implemented.

ALGORITHM (to be implemented in Phase 4):
  For each draft token x_i (i = 0..K-1):
    - r ~ Uniform(0, 1)
    - Accept if r < min(1, p_target(x_i) / p_draft(x_i))
    - On rejection: resample from max(0, p_target - p_draft) normalized.
  If all K accepted, sample a bonus token from p_target at position K.

CORRECTNESS REQUIREMENT:
  The output distribution must be statistically indistinguishable from
  standard (non-speculative) sampling from the target model.
  This is tested in Phase 4 via a chi-squared goodness-of-fit test.
"""

from __future__ import annotations
from typing import NamedTuple


class RejectionSamplerResult(NamedTuple):
    accepted_tokens: list[int]   # Tokens accepted (including bonus if all accepted)
    num_accepted: int             # Number of draft tokens accepted (0..K)
    acceptance_rate: float        # Fraction accepted this step


# FORWARD DECLARATION — Phase 4, not yet implemented.
def rejection_sample(
    draft_token_ids: list[int],
    draft_logprobs,   # Tensor [K, vocab]
    target_logprobs,  # Tensor [K+1, vocab]
    temperature: float = 1.0,
) -> RejectionSamplerResult:
    raise NotImplementedError("rejection_sample: Phase 4 — not yet implemented.")
