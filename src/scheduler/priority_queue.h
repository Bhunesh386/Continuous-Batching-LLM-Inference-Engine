#pragma once
// src/scheduler/priority_queue.h
// Phase 3 — Lock-free MPSC/MPMC priority request queue.
// FORWARD DECLARATION — Phase 3, not yet implemented.
// Algorithm: bounded MPMC ring buffer with CAS-based head/tail advancement,
// priority ordering maintained by a separate heap on the consumer side
// (separated so producers get O(1) push, consumer does O(log n) pop).

#include "common/types.h"

#include <atomic>
#include <cstdint>
#include <memory>
#include <optional>

namespace pie::scheduler {

struct Request;

// ─── BoundedMPMCQueue ─────────────────────────────────────────────────────
// Lock-free MPMC ring buffer, capacity must be a power of two.
// Based on the Dmitry Vyukov MPMC queue design.
template <typename T>
class BoundedMPMCQueue {
    // FORWARD DECLARATION — Phase 3, not yet implemented.
public:
    explicit BoundedMPMCQueue(size_t capacity);
    ~BoundedMPMCQueue();

    // Returns false if the queue is full.
    [[nodiscard]] bool push(T&& item) noexcept;

    // Returns std::nullopt if the queue is empty.
    [[nodiscard]] std::optional<T> pop() noexcept;

    [[nodiscard]] size_t size() const noexcept;
    [[nodiscard]] bool   empty() const noexcept;

private:
    struct Cell {
        std::atomic<size_t> sequence;
        T data;
    };

    alignas(64) std::unique_ptr<Cell[]> buffer_;
    size_t capacity_mask_;
    alignas(64) std::atomic<size_t> enqueue_pos_{0};
    alignas(64) std::atomic<size_t> dequeue_pos_{0};
};

// ─── PriorityRequestQueue ─────────────────────────────────────────────────
// Combines the lock-free ring buffer with a priority heap on the consumer
// side.  Producers push into the ring; the scheduler thread drains the ring
// into its priority heap and pops the highest-priority item each step.
class PriorityRequestQueue {
    // FORWARD DECLARATION — Phase 3, not yet implemented.
public:
    explicit PriorityRequestQueue(size_t ring_capacity = 4096);

    // Producer-side: O(1) amortized, lock-free.
    [[nodiscard]] bool enqueue(std::shared_ptr<Request> req);

    // Consumer-side: drain ring buffer into heap, then pop highest priority.
    // Must be called from a single consumer thread only.
    [[nodiscard]] std::shared_ptr<Request> dequeue_highest_priority();

    // Apply aging to all waiting requests (called each scheduling step).
    void apply_aging(float aging_rate);

    [[nodiscard]] size_t pending_count() const noexcept;
};

}  // namespace pie::scheduler
