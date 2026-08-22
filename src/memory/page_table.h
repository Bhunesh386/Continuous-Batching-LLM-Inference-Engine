#pragma once
// src/memory/page_table.h
// Phase 1 — Per-sequence logical-to-physical block page table.
//
// CONTRACT:
//   - Maps logical block indices (0, 1, 2, …) to physical BlockIds.
//   - Supports non-contiguous physical placement (key correctness property).
//   - Reference-counted via PhysicalBlockPool so copy-on-write works correctly.
//   - NOT thread-safe by itself — callers (scheduler) must hold a per-sequence lock.
//
// FORWARD DECLARATION — Phase 1, not yet implemented.

#include "common/types.h"
#include "memory/block_allocator.h"

#include <cstdint>
#include <optional>
#include <variant>
#include <vector>

namespace pie::memory {

class BlockAllocator;

class PageTable {
public:
    explicit PageTable(SeqId seq_id, BlockAllocator* allocator);
    ~PageTable();

    // Non-copyable (to avoid accidental shared ownership confusion).
    // Use clone() to explicitly create a CoW copy.
    PageTable(const PageTable&) = delete;
    PageTable& operator=(const PageTable&) = delete;

    // Movable.
    PageTable(PageTable&&) noexcept = default;
    PageTable& operator=(PageTable&&) noexcept = default;

    // Append a new logical block at the end of this sequence's page table.
    // Returns the physical BlockId of the newly allocated block, or an error.
    [[nodiscard]] std::variant<BlockId, AllocError> append_block();

    // Resolve logical block index → physical BlockId.
    // Returns std::nullopt if the logical index is out of range.
    [[nodiscard]] std::optional<BlockId> resolve(LogicalBlockIdx logical_idx) const noexcept;

    // Number of logical blocks currently mapped.
    [[nodiscard]] uint32_t num_blocks() const noexcept {
        return static_cast<uint32_t>(entries_.size());
    }

    // Release all mapped blocks back to the allocator.
    void free_all();

    // Create a copy-on-write fork of this page table (used by speculative decoding
    // to create a speculative branch without copying KV data).
    // The forked table shares physical blocks (add_ref'd) with the original.
    [[nodiscard]] PageTable clone() const;

    // Sequence this page table belongs to.
    [[nodiscard]] SeqId seq_id() const noexcept { return seq_id_; }

    // Read-only view of the physical block ID vector (for kernel arguments).
    [[nodiscard]] const std::vector<BlockId>& block_table() const noexcept { return entries_; }

private:
    SeqId           seq_id_;
    BlockAllocator* allocator_;   // Non-owning.
    std::vector<BlockId> entries_; // entries_[logical_idx] = physical BlockId
};

}  // namespace pie::memory
