"""
src/serving/grpc_server.py
Phase 5 — gRPC server implementing InferenceService.
FORWARD DECLARATION — Phase 5, not yet implemented.

CONTRACT (Phase 5):
  - Implements server-streaming Generate RPC.
  - Translates incoming GenerateRequest into scheduler.Request objects.
  - Streams GenerateResponse messages (one per token) back to the client.
  - Applies back-pressure: if client is slow, applies flow control via
    asyncio back-pressure rather than unbounded buffering.
"""

# FORWARD DECLARATION — Phase 5, not yet implemented.
async def serve(host: str = "0.0.0.0", port: int = 50051) -> None:
    raise NotImplementedError("grpc_server.serve: Phase 5 — not yet implemented.")
