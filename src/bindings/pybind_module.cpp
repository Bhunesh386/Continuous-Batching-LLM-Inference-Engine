// src/bindings/pybind_module.cpp
// pybind11 bridge: C++ core <-> Python.
// Phase 0 stub — registers an empty module that imports cleanly.
// Real bindings (BlockAllocator, PageTable, BatchComposition) added in Phase 3.

// FORWARD DECLARATION — Phase 3, not yet implemented.

#include <pybind11/pybind11.h>

namespace py = pybind11;

PYBIND11_MODULE(_pie_core, m) {
    m.doc() = "paged-infer-engine C++ core bindings (Phase 0 stub — no symbols yet)";
    m.attr("__version__") = "0.1.0-phase0";

    // FORWARD DECLARATION — Phase 3: will bind BlockAllocator, PageTable,
    // ContinuousBatcher, and BatchComposition here.
}
