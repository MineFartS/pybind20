/*
    pybind20/string.h: Runtime string encoding and decoding helpers

    Copyright (c) 2026 Phil Hunt <philiphuntiv@gmail.com>

    All rights reserved. Use of this source code is governed by a
    BSD-style license that can be found in the LICENSE file.
*/
#pragma once

#include <string>

#include "pybind20.h"

namespace pybind20 {
namespace string {

    namespace py = pybind20;
    using std::string;

    inline string encode(
        const py::handle& obj,
        const string& encoding = "utf-8",
        const string& errors = "surrogateescape"
    ) {
        return py::str(obj)
            .attr("encode")(encoding, errors)
            .cast<string>();
    }

    inline py::str decode(
        const string& _str,
        const string& encoding = "utf-8",
        const string& errors = "surrogateescape"
    ) {
        return py::bytes(_str)
            .attr("decode")(encoding, errors)
            .cast<py::str>();
    }

}}
