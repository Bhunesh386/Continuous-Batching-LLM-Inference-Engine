"""
src/speculative/target_verifier.py
Phase 4 — Target model single-pass scorer for K draft tokens.
FORWARD DECLARATION — Phase 4, not yet implemented.

CONTRACT (Phase 4):
  Input : sequence state + K draft tokens + target model
  Output: target logprobs tensor of shape [K+1, vocab_size] (K draft positions + 1 bonus position)
"""

# FORWARD DECLARATION — Phase 4, not yet implemented.
class TargetVerifier:
    def __init__(self, target_model, tokenizer):
        raise NotImplementedError("TargetVerifier: Phase 4 — not yet implemented.")

    def score_drafts(self, input_ids, draft_tokens, past_key_values, page_table):
        raise NotImplementedError("TargetVerifier.score_drafts: Phase 4 — not yet implemented.")
