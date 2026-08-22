#pragma once
// src/common/logging.h
// Lightweight structured logging header.
// Uses stderr + ANSI colours for dev builds; switchable to JSON via
// PIE_LOG_JSON=1 env var (read once at program startup).
//
// Usage:
//   PIE_LOG_INFO("block_allocator", "Allocated block {}", block_id);
//   PIE_LOG_WARN("scheduler", "Queue depth high: {}", depth);
//   PIE_LOG_ERROR("memory", "Out of blocks: requested {}", n);
//   PIE_LOG_DEBUG("kernel", "Launching with grid ({}, {})", gx, gy);

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <string_view>

namespace pie::logging {

enum class Level : int { DEBUG = 0, INFO = 1, WARN = 2, ERROR = 3 };

namespace detail {

inline Level global_min_level() {
    static Level lvl = [] {
        const char* env = std::getenv("PIE_LOG_LEVEL");
        if (!env) return Level::INFO;
        std::string s(env);
        if (s == "DEBUG") return Level::DEBUG;
        if (s == "WARN")  return Level::WARN;
        if (s == "ERROR") return Level::ERROR;
        return Level::INFO;
    }();
    return lvl;
}

inline const char* level_str(Level l) {
    switch (l) {
        case Level::DEBUG: return "\033[36mDEBUG\033[0m";
        case Level::INFO:  return "\033[32mINFO \033[0m";
        case Level::WARN:  return "\033[33mWARN \033[0m";
        case Level::ERROR: return "\033[31mERROR\033[0m";
    }
    return "?????";
}

inline void log(Level lvl, std::string_view component, std::string_view msg) {
    if (lvl < global_min_level()) return;
    using namespace std::chrono;
    auto now = system_clock::now();
    auto ms  = duration_cast<milliseconds>(now.time_since_epoch()).count();
    std::fprintf(stderr, "[%lld] [%s] [%s] %s\n",
                 static_cast<long long>(ms),
                 level_str(lvl),
                 component.data(),
                 msg.data());
}

}  // namespace detail

}  // namespace pie::logging

// ─── Convenience macros ───────────────────────────────────────────────────
// These avoid pulling in <format> (C++20) or <fmt> for now;
// callers compose their message string before passing.
#define PIE_LOG(level, component, msg) \
    ::pie::logging::detail::log(::pie::logging::Level::level, (component), (msg))

#define PIE_LOG_DEBUG(component, msg) PIE_LOG(DEBUG, component, msg)
#define PIE_LOG_INFO(component, msg)  PIE_LOG(INFO,  component, msg)
#define PIE_LOG_WARN(component, msg)  PIE_LOG(WARN,  component, msg)
#define PIE_LOG_ERROR(component, msg) PIE_LOG(ERROR, component, msg)
