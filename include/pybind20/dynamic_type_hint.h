/*
    pybind20/dynamic_type_hint.h: Wrapper for runtime Python type annotations

    Copyright (c) 2026 Phil Hunt <philiphuntiv@gmail.com>

    All rights reserved. Use of this source code is governed by a
    BSD-style license that can be found in the LICENSE file.
*/
#pragma once

#include "pybind20.h"
#include "typing.h"

#include <algorithm>
#include <cstddef>
#include <utility>

/**
 * @file dynamic_type_hint.h
 * @brief Defines strong C++ wrapper types around `pybind20::object` that emit
 *        custom Python type annotations for docstrings and stub generators
 *        (e.g., `pybind20-stubgen`).
 *
 * @example
 * @code{.cpp}
 * #include <pybind20/pybind20.h>
 * #include <pybind20/dynamic_type_hint.h>
 *
 * namespace py = pybind20;
 *
 * // 1. Declare a strongly-typed wrapper with its module and attribute names
 * PYBIND20_DYNAMIC_TYPE_HINT(PathTypeHint, "pathlib", "Path")
 *
 * // 2. Use it as a parameter or return type in C++ functions
 * PathTypeHint get_path() {
 *     return { py::module_::import("pathlib").attr("Path")("/tmp") };
 * }
 *
 * // 3. Register the hint in your module so stubgen emits the proper import
 * PYBIND20_MODULE(example, m) {
 *     py::register_dynamic_type_hint<PathTypeHint>(m);
 *     m.def("get_path", &get_path);
 * }
 * @endcode
 */

namespace pybind20 {

    using typing::StringLiteral;

    template <StringLiteral ModuleStr, StringLiteral AttrStr>
    struct dynamic_type_hint {
        object i;
        static constexpr const auto &modl_name = ModuleStr.name;
        static constexpr const auto &attr_name = AttrStr.name;

        dynamic_type_hint() = default;
        dynamic_type_hint(object obj) : i(std::move(obj)) {}
        dynamic_type_hint(handle h) : i(reinterpret_borrow<object>(h)) {}
    };

    template <typename HintType>
    inline void register_dynamic_type_hint(module_ &m) {
        class_<HintType> hint_cls(m, HintType::attr_name, module_local());
        hint_cls.attr("__module__") = cast(HintType::modl_name);
    }

    namespace detail {

        template <typename T>
        struct dynamic_type_caster { public:
            
            PYBIND11_TYPE_CASTER(T, const_name(T::attr_name));

            bool load(handle src, bool) {
                if (!src) return false;
                value.i = reinterpret_borrow<object>(src);
                return true;
            }

            static handle cast(T src, return_value_policy, handle) {
                return src.i.release();
            }

        };

    } // namespace detail

} // namespace pybind20

#define PYBIND20_DYNAMIC_TYPE_HINT(TypeName, ModuleStr, AttrStr) \
    struct TypeName : ::pybind20::dynamic_type_hint<ModuleStr, AttrStr> { \
        using dynamic_type_hint::dynamic_type_hint; \
    }; \
    namespace pybind20::detail { \
        template <> \
        struct type_caster<TypeName> : dynamic_type_caster<TypeName> {}; \
    }

