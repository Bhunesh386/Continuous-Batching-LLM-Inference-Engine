"""
src/common/logging.py
Python-side structured logger for paged-infer-engine.
Wraps stdlib logging with component-tagged, level-filtered output that
matches the format of the C++ logging.h macros so mixed logs are readable.
"""

from __future__ import annotations

import logging
import os
import sys
from typing import Optional

_FMT = "[%(asctime)s.%(msecs)03d] [%(levelname)-5s] [%(component)s] %(message)s"
_DATEFMT = "%Y-%m-%dT%H:%M:%S"

_LEVEL_MAP = {
    "DEBUG": logging.DEBUG,
    "INFO":  logging.INFO,
    "WARN":  logging.WARNING,
    "WARNING": logging.WARNING,
    "ERROR": logging.ERROR,
}


def _build_handler() -> logging.Handler:
    handler = logging.StreamHandler(sys.stderr)
    handler.setFormatter(logging.Formatter(_FMT, datefmt=_DATEFMT))
    return handler


_root = logging.getLogger("pie")
_root.addHandler(_build_handler())
_root.setLevel(_LEVEL_MAP.get(os.environ.get("PIE_LOG_LEVEL", "INFO"), logging.INFO))
_root.propagate = False


class _ComponentAdapter(logging.LoggerAdapter):
    def process(self, msg, kwargs):
        kwargs.setdefault("extra", {})
        kwargs["extra"]["component"] = self.extra.get("component", "?")
        return msg, kwargs


def get_logger(component: str) -> _ComponentAdapter:
    """Return a logger tagged with the given component name."""
    child = _root.getChild(component)
    return _ComponentAdapter(child, {"component": component})
