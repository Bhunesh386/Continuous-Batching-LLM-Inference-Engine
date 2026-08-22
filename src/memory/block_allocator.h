#pragma once
// src/memory/block_allocator.h
// Phase 1 — Fixed-size physical block allocator for the KV-cache pool.
//
// INTERFACE CONTRACT (Phase 1 spec):
//   Input : a request for N contiguous logical KV-cache pages (block_size_tokens each).
//   Output: a vector of physical BlockIds mapping those logical positions.
//
// This header declares the public API.  The implementation is in block_allocator.cpp.
// See Phase 1 read-back in the project README / implementation plan for the
// algorithm description, failure modes, and DoD checklist.
//
// FORWARD DECLARATIONS for types used here that are fully defined in physical_block_pool.h:
//   class PhysicalBlockPool;  // Phase 1, implemented in physical_block_pool.{h,cpp}

#include "common/types.h"

#include <cstdint>
#include <span>
#include <string>
#include <variant>
#include <vector>

namespace pie::memory {

// ─── Error codes ─────────────────────────────────────────────────────────
enum class AllocError : uint8_t {
    OutOfMemoryBlocks = 1,   // Pool exhausted; caller must preempt or wait.
    InvalidBlockId    = 2,   // Tried to free a block that wasn't allocated.
    RefCountUnderflow = 3,   // Attempted to decrement ref count below zero.
};

std::string alloc_error_str(AllocError e);

// ─── BlockHandle ─────────────────────────────────────────────────────────
// RAII wrapper around a single physical block.  Automatically decrements
// the reference count on destruction.  Move-only (no copying).
class PhysicalBlockPool;

class BlockHandle {
public:
    BlockHandle() noexcept = default;
    BlockHandle(BlockId id, PhysicalBlockPool* pool) noexcept;
    ~BlockHandle();

    // Move semantics
    BlockHandle(BlockHandle&& other) noexcept;
    BlockHandle& operator=(BlockHandle&& other) noexcept;

    // Non-copyable
    BlockHandle(const BlockHandle&) = delete;
    BlockHandle& operator=(const BlockHandle&) = delete;

    [[nodiscard]] BlockId id() const noexcept { return id_; }
    [[nodiscard]] bool    valid() const noexcept { return id_ != kInvalidBlockId; }

    void release();  // Explicit release (handle becomes invalid afterwards)

private:
    BlockId           id_   = kInvalidBlockId;
    PhysicalBlockPool* pool_ = nullptr;
};

// ─── BlockAllocator ──────────────────────────────────────────────────────
// High-level allocator interface.  Wraps PhysicalBlockPool and page-table
// management.  One BlockAllocator instance is shared across all sequences.
//
// Thread safety: all public methods are thread-safe (internally synchronised).
// The hot-path (allocate/free) uses a lock-free free-list (see .cpp).
// Justify: the page-table update (below) uses a per-sequence mutex because
// page-table updates are infrequent relative to the decode-step rate and the
// data structure is not amenable to lock-free operation without complexity
// disproportionate to the gain.

class BlockAllocator {
public:
    explicit BlockAllocator(PhysicalBlockPool* pool);
    ~BlockAllocator() = default;

    // Allocate one physical block.  Returns a RAII BlockHandle.
    // Returns AllocError::OutOfMemoryBlocks if the pool is exhausted.
    using AllocResult = std::variant<BlockHandle, AllocError>;
    [[nodiscard]] AllocResult allocate();

    // Increment reference count on an existing block (for copy-on-write sharing).
    // Returns AllocError::InvalidBlockId if block_id is not allocated.
    [[nodiscard]] AllocError add_ref(BlockId block_id);

    // Decrement reference count; frees the block when count reaches zero.
    // Returns AllocError::RefCountUnderflow if count is already zero.
    [[nodiscard]] AllocError release(BlockId block_id);

    // Number of free physical blocks remaining.
    [[nodiscard]] uint32_t free_blocks() const noexcept;

    // Total number of physical blocks in the pool.
    [[nodiscard]] uint32_t total_blocks() const noexcept;

    // Fragmentation ratio: 1 - (largest_contiguous_free_run / total_free).
    // Returns 0.0 if there are no free blocks.
    // NOTE: for a free-list allocator this is always 0.0 at the block level
    // (each block is independently addressable); this metric becomes meaningful
    // in Phase 3 when we track sequence-level fragmentation.
    [[nodiscard]] float fragmentation_ratio() const noexcept;

private:
    PhysicalBlockPool* pool_;  // Non-owning; pool outlives all allocators.
};

}  // namespace pie::memory
