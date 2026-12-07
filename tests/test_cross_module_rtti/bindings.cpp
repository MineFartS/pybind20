#include <pybind20/pybind20.h>

#include <lib.h>

class BaseTrampoline : public lib::Base, public pybind20::trampoline_self_life_support {
public:
    using lib::Base::Base;
    int get() const override { PYBIND11_OVERLOAD(int, lib::Base, get, ); }
};

PYBIND11_MODULE(test_cross_module_rtti_bindings, m, pybind20::mod_gil_used()) {
    pybind20::classh<lib::Base, BaseTrampoline>(m, "Base")
        .def(pybind20::init<int, int>())
        .def_readwrite("a", &lib::Base::a)
        .def_readwrite("b", &lib::Base::b);

    m.def("get_foo", [](int a, int b) -> std::shared_ptr<lib::Base> {
        return std::make_shared<lib::Foo>(a, b);
    });
}
