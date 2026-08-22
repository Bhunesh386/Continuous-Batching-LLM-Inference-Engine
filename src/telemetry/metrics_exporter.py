"""
src/telemetry/metrics_exporter.py
Phase 5 — Prometheus metrics definitions and exporter.
FORWARD DECLARATION — Phase 5, not yet implemented.

Metrics to be exported:
  - pie_request_latency_seconds  (Histogram, labels: model, priority)
  - pie_tokens_per_second        (Gauge)
  - pie_batch_size               (Gauge, sampled every decode step)
  - pie_kv_cache_occupancy_ratio (Gauge, 0.0–1.0)
  - pie_kv_cache_fragmentation   (Gauge, 0.0–1.0)
  - pie_speculative_acceptance_rate (Gauge)
  - pie_preemption_total         (Counter)
"""

# FORWARD DECLARATION — Phase 5, not yet implemented.
class MetricsExporter:
    def __init__(self, port: int = 9090):
        raise NotImplementedError("MetricsExporter: Phase 5 — not yet implemented.")

    def start(self) -> None:
        raise NotImplementedError

    def record_request_latency(self, latency_seconds: float, priority: int) -> None:
        raise NotImplementedError

    def set_kv_cache_occupancy(self, ratio: float) -> None:
        raise NotImplementedError

    def set_kv_cache_fragmentation(self, ratio: float) -> None:
        raise NotImplementedError

    def set_batch_size(self, n: int) -> None:
        raise NotImplementedError

    def set_speculative_acceptance_rate(self, rate: float) -> None:
        raise NotImplementedError

    def inc_preemption_count(self) -> None:
        raise NotImplementedError
