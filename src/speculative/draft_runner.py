"""
src/speculative/draft_runner.py
Phase 4 — Draft model autoregressive token generator.
FORWARD DECLARATION — Phase 4, not yet implemented.

CONTRACT (Phase 4):
  Input : sequence state (token ids + KV cache page table), draft model, K (num speculative tokens)
  Output: K candidate token ids + draft logprobs tensor of shape [K, vocab_size]
"""

# FORWARD DECLARATION — Phase 4, not yet implemented.
class DraftRunner:
    def __init__(self, draft_model, tokenizer, num_speculative_tokens: int):
        raise NotImplementedError("DraftRunner: Phase 4 — not yet implemented.")

    def generate_drafts(self, input_ids, past_key_values, page_table):
        raise NotImplementedError("DraftRunner.generate_drafts: Phase 4 — not yet implemented.")
