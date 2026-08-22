"""
src/common/config.py
Central configuration dataclass for the paged-infer-engine.
All tuneable knobs live here; modules read from a singleton instance
so there is one source of truth at runtime.
"""

from __future__ import annotations

import os
from dataclasses import dataclass, field
from typing import Literal


@dataclass
class MemoryConfig:
    """KV-cache physical block pool configuration."""

    # Number of tokens stored per physical block.
    # Must be a multiple of 16 (Triton tiling assumption).
    block_size_tokens: int = 16

    # Total number of physical blocks to pre-allocate.
    # At FP16, each block for a typical model (32 layers, 32 heads, head_dim=128)
    # costs: 16 tokens × 32 layers × 32 heads × 128 dims × 2 (K+V) × 2 bytes ≈ 8 MiB.
    # Adjust to fit your GPU VRAM budget.
    max_blocks: int = 4096

    # Fraction of total GPU VRAM to reserve for the block pool (alternative
    # to max_blocks — whichever is smaller wins at startup).
    gpu_memory_fraction: float = 0.90

    def __post_init__(self) -> None:
        assert self.block_size_tokens % 16 == 0, \
            f"block_size_tokens must be a multiple of 16, got {self.block_size_tokens}"
        assert 0.0 < self.gpu_memory_fraction <= 1.0, \
            "gpu_memory_fraction must be in (0, 1]"


@dataclass
class ModelConfig:
    """Model architecture knobs (must match the loaded checkpoint)."""

    num_layers: int = 32
    num_kv_heads: int = 32
    head_dim: int = 128
    dtype: Literal["fp16", "bf16", "fp32"] = "fp16"
    vocab_size: int = 32000

    @property
    def kv_bytes_per_token_per_layer(self) -> int:
        dtype_bytes = {"fp16": 2, "bf16": 2, "fp32": 4}[self.dtype]
        # K + V, each of shape (num_kv_heads, head_dim)
        return 2 * self.num_kv_heads * self.head_dim * dtype_bytes


@dataclass
class SchedulerConfig:
    """Continuous batching scheduler knobs."""

    # Maximum number of sequences in a single forward-pass batch.
    max_batch_size: int = 64

    # Maximum total tokens (prompt + generated) across all sequences in a batch.
    max_tokens_per_batch: int = 8192

    # Starvation-prevention aging: priority score increment per scheduling step
    # for a waiting request.  Set to 0 to disable aging.
    priority_aging_rate: float = 0.01

    # Time (seconds) after which a waiting request's effective priority reaches
    # the top tier regardless of its base priority.
    max_wait_seconds: float = 30.0

    # Victim-selection policy when OOM forces preemption.
    # "lowest_priority"  : preempt the sequence with highest priority number (= lowest pri).
    # "longest_remaining": preempt the sequence estimated to need the most future tokens.
    preemption_policy: Literal["lowest_priority", "longest_remaining"] = "lowest_priority"

    # Strategy when a sequence is preempted.
    # "recompute": drop KV cache, restart from scratch when resources free up.
    # "swap"     : copy KV cache to host RAM, swap back in when resources free up.
    preemption_strategy: Literal["recompute", "swap"] = "recompute"


@dataclass
class SpeculativeConfig:
    """Speculative decoding knobs."""

    enabled: bool = False

    # Number of draft tokens to propose per step.
    num_speculative_tokens: int = 4

    # If the rolling acceptance rate drops below this threshold, speculation
    # is automatically disabled to avoid being net-negative.
    min_acceptance_rate: float = 0.5

    # Window (in steps) over which acceptance rate is averaged.
    acceptance_rate_window: int = 100


@dataclass
class ServingConfig:
    """Network serving configuration."""

    grpc_host: str = "0.0.0.0"
    grpc_port: int = 50051
    ws_host: str = "0.0.0.0"
    ws_port: int = 8765
    metrics_port: int = 9090

    # Maximum concurrent in-flight requests (beyond this, new requests are
    # queued or rejected with RESOURCE_EXHAUSTED).
    max_concurrent_requests: int = 256

    # Back-pressure: maximum number of output tokens to buffer per request
    # before applying flow control to the generator.
    max_output_buffer_tokens: int = 512


@dataclass
class EngineConfig:
    """Top-level configuration for the entire inference engine."""

    memory: MemoryConfig = field(default_factory=MemoryConfig)
    model: ModelConfig = field(default_factory=ModelConfig)
    scheduler: SchedulerConfig = field(default_factory=SchedulerConfig)
    speculative: SpeculativeConfig = field(default_factory=SpeculativeConfig)
    serving: ServingConfig = field(default_factory=ServingConfig)

    # Logging level: DEBUG | INFO | WARN | ERROR
    log_level: str = field(default_factory=lambda: os.environ.get("PIE_LOG_LEVEL", "INFO"))

    @classmethod
    def from_env(cls) -> "EngineConfig":
        """Construct config from environment variables (override defaults)."""
        cfg = cls()
        if v := os.environ.get("PIE_MAX_BLOCKS"):
            cfg.memory.max_blocks = int(v)
        if v := os.environ.get("PIE_BLOCK_SIZE"):
            cfg.memory.block_size_tokens = int(v)
        if v := os.environ.get("PIE_MAX_BATCH_SIZE"):
            cfg.scheduler.max_batch_size = int(v)
        if v := os.environ.get("PIE_SPECULATIVE"):
            cfg.speculative.enabled = v.lower() in ("1", "true", "yes")
        return cfg


# Module-level singleton — modules can import this directly.
_default_config: EngineConfig | None = None


def get_config() -> EngineConfig:
    global _default_config
    if _default_config is None:
        _default_config = EngineConfig.from_env()
    return _default_config


def set_config(cfg: EngineConfig) -> None:
    """Override the singleton (useful in tests)."""
    global _default_config
    _default_config = cfg
