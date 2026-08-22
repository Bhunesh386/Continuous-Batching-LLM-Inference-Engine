#pragma once
// src/scheduler/continuous_batcher.h
// Phase 3 — Iteration-level batching engine.
// FORWARD DECLARATION — Phase 3, not yet implemented.

#include "common/types.h"
#include "scheduler/priority_queue.h"
#include "scheduler/request.h"
#include "memory/block_allocator.h"

#include <memory>
#include <vector>

namespace pie::scheduler {

struct SchedulerConfig;

// BatchComposition is what gets passed to the model execution loop each step.
struct BatchComposition {
    std::vector<std::shared_ptr<Request>> active_requests;
    // Parallel vector: the next token position for each request this step.
    std::vector<uint32_t> token_positions;
};

// ContinuousBatcher implements iteration-level scheduling:
//   - each call to schedule() returns the BatchComposition for one decode step.
//   - completed requests are retired; new requests are admitted from the queue.
//   - under OOM pressure, the configured victim-selection + preemption strategy fires.
class ContinuousBatcher {
    // FORWARD DECLARATION — Phase 3, not yet implemented.
public:
    ContinuousBatcher(
        memory::BlockAllocator* allocator,
        PriorityRequestQueue*   queue,
        uint32_t max_batch_size,
        uint32_t max_tokens_per_batch,
        float    priority_aging_rate,
        float    max_wait_seconds
    );

    // Called once per decode step by the engine main loop.
    [[nodiscard]] BatchComposition schedule();

    // Submit a completed request's results back (marks it finished).
    void on_request_finished(SeqId seq_id);

    // Report current active batch size.
    [[nodiscard]] uint32_t active_batch_size() const noexcept;

    // Trigger preemption of the worst victim in the active batch.
    // Returns the preempted SeqId, or kInvalidSeqId if nothing could be preempted.
    [[nodiscard]] SeqId preempt_victim();

private:
    memory::BlockAllocator* allocator_;
    PriorityRequestQueue*   queue_;
    uint32_t max_batch_size_;
    uint32_t max_tokens_per_batch_;
    float    aging_rate_;
    float    max_wait_seconds_;
    std::vector<std::shared_ptr<Request>> active_;
};

}  // namespace pie::scheduler
