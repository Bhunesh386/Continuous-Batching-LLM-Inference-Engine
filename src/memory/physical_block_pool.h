#pragma once
// src/memory/physical_block_pool.h
// Phase 1 — Pre-allocated contiguous VRAM arena, sliced into fixed-size blocks.
//
// CONTRACT:
//   - Allocates a CUDA device memory arena of max_blocks * block_bytes at construction.
//   - Maintains a lock-free free-list (stack-based, implemented with atomics).
//   - Each physical block has an atomic reference count for copy-on-write sharing.
//   - allocate() / release() are O(1) amortized and thread-safe.
//
// FORWARD DECLARATION — Phase 1, not yet implemented (full implementation in Phase 1).

#include "common/types.h"

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>

namespace pie::memory {

// ─── BlockMetadata ────────────────────────────────────────────────────────
// Per-block metadata stored in host RAM (not in the VRAM arena).
struct alignas(64) BlockMetadata {
    // Atomic reference count. 0 = free.
    std::atomic<uint32_t> ref_count{0};

    // Device pointer to the start of this block's KV data within the VRAM arena.
    // Null when the block is free.
    void* device_ptr{nullptr};

    // Constructor
    BlockMetadata() = default;
    // Non-copyable, non-movable (atomics)
    BlockMetadata(const BlockMetadata&) = delete;
    BlockMetadata& operator=(const BlockMetadata&) = delete;
};

// ─── PhysicalBlockPool ───────────────────────────────────────────────────
// FORWARD DECLARATION — Phase 1, not yet implemented.
class PhysicalBlockPool {
public:
    // block_size_bytes: bytes per block (= block_size_tokens × layers × heads × head_dim × 2 × dtype_size)
    // max_blocks      : total number of blocks to allocate
    PhysicalBlockPool(size_t block_size_bytes, uint32_t max_blocks);
    ~PhysicalBlockPool();

    // Non-copyable, non-movable
    PhysicalBlockPool(const PhysicalBlockPool&) = delete;
    PhysicalBlockPool& operator=(const PhysicalBlockPool&) = delete;

    // Allocate one block — O(1), lock-free.
    // Returns kInvalidBlockId if pool is exhausted.
    [[nodiscard]] BlockId allocate() noexcept;

    // Increment reference count on a block — O(1), lock-free.
    void add_ref(BlockId id) noexcept;

    // Decrement reference count.  Frees block when count reaches 0 — O(1), lock-free.
    // Calling with id == kInvalidBlockId or on a free block is undefined behavior in
    // release builds; asserted in debug builds.
    void release(BlockId id) noexcept;

    // Number of free blocks (approximate — races are benign, used for monitoring only).
    [[nodiscard]] uint32_t approx_free_blocks() const noexcept;

    // Device pointer for block `id` (to pass to kernels).
    [[nodiscard]] void* device_ptr(BlockId id) const noexcept;

    // Total blocks.
    [[nodiscard]] uint32_t capacity() const noexcept { return max_blocks_; }

    // Block size in bytes.
    [[nodiscard]] size_t block_size_bytes() const noexcept { return block_size_bytes_; }

private:
    // FORWARD DECLARATION — Phase 1, not yet implemented.
    // Lock-free free-list using a Treiber stack over BlockId values.
    // Head stores the index of the top-of-stack block; each block's
    // "next" pointer is stored in free_list_next_[id].
    struct TreiberStackHead {
        std::atomic<uint32_t> top{0};  // index into pool; kInvalidBlockId sentinel
    };

    size_t   block_size_bytes_;
    uint32_t max_blocks_;

    // Host-side per-block metadata array.
    std::unique_ptr<BlockMetadata[]> metadata_;

    // Device arena pointer (CUDA device memory).
    void* device_arena_{nullptr};

    // Free-list next-pointer array (host-side, one per block).
    std::vector<std::atomic<uint32_t>> free_list_next_;

    // Treiber stack head.
    TreiberStackHead free_list_head_;

    // Approximate free count (updated non-atomically for monitoring).
    std::atomic<uint32_t> free_count_{0};
};

}  // namespace pie::memory
