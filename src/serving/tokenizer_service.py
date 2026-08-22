"""
src/serving/tokenizer_service.py
Phase 5 — Tokenizer service: encodes/decodes text ↔ token IDs.
FORWARD DECLARATION — Phase 5, not yet implemented.
"""

# FORWARD DECLARATION — Phase 5, not yet implemented.
class TokenizerService:
    def __init__(self, model_name_or_path: str):
        raise NotImplementedError("TokenizerService: Phase 5 — not yet implemented.")

    def encode(self, text: str) -> list[int]:
        raise NotImplementedError

    def decode(self, token_ids: list[int]) -> str:
        raise NotImplementedError

    def decode_token(self, token_id: int) -> str:
        raise NotImplementedError
