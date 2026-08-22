#pragma once
// src/scheduler/request.h
// Phase 3 — Request type: the unit of work admitted by the scheduler.
// FORWARD DECLARATION — Phase 3, not yet implemented.

#include "common/types.h"
#include "memory/page_table.h"

#include <chrono>
#include <memory>
#include <string>
#include <vector>

namespace pie::scheduler {

enum class RequestState : uint8_t {
    Queued      = 0,  // Waiting for admission to a batch
    Running     = 1,  // Currently in the active batch
    Preempted   = 2,  // Evicted from batch due to memory pressure
    Completed   = 3,  // Sequence finished (EOS or max_tokens)
    Cancelled   = 4,  // Client cancelled
};

struct Request {
    SeqId       seq_id;
    std::string request_id;  // Client-assigned unique string
    std::vector<TokenId> prompt_token_ids;
    std::vector<TokenId> output_token_ids;

    // Sampling parameters
    float    temperature     = 1.0f;
    float    top_p           = 1.0f;
    uint32_t max_new_tokens  = 256;
    bool     use_speculative = false;
    Priority priority        = 100;

    // Scheduling metadata
    RequestState  state       = RequestState::Queued;
    float         eff_priority = 0.0f;   // priority + aging bonus
    std::chrono::steady_clock::time_point arrival_time;

    // KV-cache page table — allocated by scheduler on admission.
    // Null until the request is admitted.
    std::unique_ptr<memory::PageTable> page_table;

    // Total tokens consumed (prompt + generated so far).
    [[nodiscard]] uint32_t total_tokens() const noexcept {
        return static_cast<uint32_t>(prompt_token_ids.size() + output_token_ids.size());
    }

    [[nodiscard]] bool is_finished() const noexcept {
        return state == RequestState::Completed || state == RequestState::Cancelled;
    }
};

}  // namespace pie::scheduler
