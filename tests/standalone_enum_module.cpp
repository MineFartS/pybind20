// Copyright (c) 2026 The pybind Community.

#include <pybind20/pybind20.h>

namespace standalone_enum_module_ns {
enum SomeEnum {};
} // namespace standalone_enum_module_ns

using namespace standalone_enum_module_ns;

PYBIND11_MODULE(standalone_enum_module, m, pybind20::mod_gil_used()) { // Added in PR #6015
    pybind20::enum_<SomeEnum> some_enum_wrapper(m, "SomeEnum");
}
