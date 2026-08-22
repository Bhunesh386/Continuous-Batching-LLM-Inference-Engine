#pragma once
// src/common/types.h
// Fundamental type aliases and constants shared across all C++ modules.
// PHASE 0 — all definitions here are "type infrastructure"; no algorithms.

#include <cstddef>
#include <cstdint>
#include <limits>
#include <string>

namespace pie {

// ─── Block / page identifiers ─────────────────────────────────────────────
// Physical block ID — an index into the PhysicalBlockPool's flat arena.
using BlockId = uint32_t;

// Sentinel value meaning "no block" / "invalid block".
inline constexpr BlockId kInvalidBlockId = std::numeric_limits<BlockId>::max();

// Sequence (request) identifier — assigned by the scheduler at admission.
using SeqId = uint64_t;
inline constexpr SeqId kInvalidSeqId = std::numeric_limits<SeqId>::max();

// Logical block index within a single sequence's page table.
using LogicalBlockIdx = uint32_t;

// ─── Memory / tensor sizes ────────────────────────────────────────────────
// Number of tokens held in one KV-cache block.
// Chosen to be a multiple of 16 to match Triton tiling assumptions.
// Overridable at runtime via Config (see config.py / config.h if added later).
inline constexpr uint32_t kDefaultBlockSizeTokens = 16;

// Max number of physical blocks in the pool (default; overridden by Config).
inline constexpr uint32_t kDefaultMaxBlocks = 4096;

// ─── Scheduling / priority ────────────────────────────────────────────────
// Priority 0 = highest, UINT32_MAX = lowest.
using Priority = uint32_t;
inline constexpr Priority kHighestPriority = 0;
inline constexpr Priority kLowestPriority  = std::numeric_limits<Priority>::max();

// ─── Token type ───────────────────────────────────────────────────────────
using TokenId = int32_t;
inline constexpr TokenId kEosTokenId = 2;  // standard <eos> for most HF models; overridable

// ─── Floating-point precision tag ────────────────────────────────────────
enum class DType : uint8_t {
    FP32 = 0,
    FP16 = 1,
    BF16 = 2,
};

// Returns the byte size of a single element for a given DType.
inline constexpr size_t dtype_size(DType dt) noexcept {
    switch (dt) {
        case DType::FP32: return 4;
        case DType::FP16: return 2;
        case DType::BF16: return 2;
    }
    return 0;  // unreachable
}

}  // namespace pie
