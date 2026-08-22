"""
src/speculative/tests/test_rejection_sampler.py
Phase 4 unit test stub.
FORWARD DECLARATION — Phase 4 tests, not yet implemented.

Will test:
  - Statistical equivalence of speculative vs. non-speculative output distribution
    (chi-squared / KL divergence test over N samples).
  - Rejection sampling always accepts when draft == target distribution.
  - Rejection sampling always rejects when draft and target are disjoint.
  - Resampled token on rejection is drawn from (p_target - p_draft)+ normalized.
"""
import pytest


def test_placeholder_phase0():
    assert True
