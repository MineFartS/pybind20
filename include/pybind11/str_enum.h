/*
    pybind11/str_enum.h: Wrapper for enum classes with string returns

    Copyright (c) 2026 Phil Hunt <philiphuntiv@gmail.com>

    All rights reserved. Use of this source code is governed by a
    BSD-style license that can be found in the LICENSE file.
*/
#pragma once

#include "lib/magic_enum.hpp"

#include "pybind11.h"
#include "native_enum.h"

namespace pybind11 {

    template <typename T>
    object str_enum(handle m, const char* name) {

        // Construct "enum.Enum" base class
        native_enum<T> _enum_obj = {m, name, "enum.Enum"};
        
        // Register Enum Members
        for (const auto& [value, name_view] : magic_enum::enum_entries<T>()) {
            _enum_obj.value(name_view.data(), value);
        }
        _enum_obj.finalize();

        // Retrieve the generated Python Enum object
        object _cls = m.attr(name);

        // Register Member Values
        for (handle member : _cls.attr("__members__").attr("values")()) {
            member.attr("_value_") = to_string(member.cast<T>());
        }

        return _cls;
    }

}

