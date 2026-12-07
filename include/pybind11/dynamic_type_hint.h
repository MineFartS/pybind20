/*
    pybind11/dynamic_type_hint.h: Wrapper for runtime Python type annotations

    Copyright (c) 2026 Phil Hunt <philiphuntiv@gmail.com>

    All rights reserved. Use of this source code is governed by a
    BSD-style license that can be found in the LICENSE file.
*/
#pragma once

#include "detail/descr.h"
#include "pytypes.h"
#include "cast.h"
#include "pybind11.h"

#include <type_traits>

/**
 * @file dynamic_type_hint.h
 * @brief Defines strong C++ wrapper types around `pybind11::object` that emit
 *        custom Python type annotations for docstrings and stub generators
 *        (e.g., `pybind11-stubgen`).
 *
 * @example
 * @code{.cpp}
 * #include <pybind11/pybind11.h>
 * #include <pybind11/dynamic_type_hint.h>
 *
 * namespace py = pybind11;
 *
 * // 1. Declare a strongly-typed wrapper with its module and attribute names
 * PYBIND11_DYNAMIC_TYPE_HINT(PathTypeHint, "pathlib", "Path")
 *
 * // 2. Use it as a parameter or return type in C++ functions
 * PathTypeHint get_path() {
 *     return { py::module_::import("pathlib").attr("Path")("/tmp") };
 * }
 *
 * // 3. Register the hint in your module so stubgen emits the proper import
 * PYBIND11_MODULE(example, m) {
 *     py::register_dynamic_type_hint<PathTypeHint>(m);
 *     m.def("get_path", &get_path);
 * }
 * @endcode
 */

namespace pybind11 {

    template <typename ModuleDescr, typename AttrDescr>
    struct dynamic_type_hint {
        object i;
        static constexpr auto modl_name = ModuleDescr{};
        static constexpr auto attr_name = AttrDescr{};
    };

    template <typename HintType>
    inline void register_dynamic_type_hint(module_ &m) {
        class_<HintType> hint_cls(m, HintType::attr_name.text, module_local());
        hint_cls.attr("__module__") = cast(HintType::modl_name.text);
    }

    namespace detail {

        template <typename T>
        struct dynamic_type_caster {
            
            PYBIND11_TYPE_CASTER(T, T::attr_name);

            bool load(handle src, bool) {
                value.i = reinterpret_borrow<object>(src);
                return true;
            }

            static handle cast(T src, return_value_policy, handle) {
                return src.i.release();
            }

        };

    } // namespace detail

} // namespace pybind11

#define PYBIND11_DYNAMIC_TYPE_HINT(TypeName, ModuleStr, AttrStr) \
    struct TypeName : ::pybind11::dynamic_type_hint< \
        decltype(PYBIND11_CSTR(ModuleStr)), \
        decltype(PYBIND11_CSTR(AttrStr)) \
    > {}; \
    namespace pybind11::detail { \
        template <> struct type_caster<TypeName> : dynamic_type_caster<TypeName> {}; \
    }

