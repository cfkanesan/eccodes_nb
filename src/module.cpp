#include <nanobind/eigen/dense.h>
#include <nanobind/nanobind.h>
#include <nanobind/stl/filesystem.h>
#include <nanobind/stl/optional.h>
#include <nanobind/stl/string.h>
#include <nanobind/stl/unordered_map.h>
#include <nanobind/stl/variant.h>
#include <nanobind/stl/vector.h>

#include "field.h"
#include "reader.h"

namespace nb = nanobind;
using namespace nb::literals;

using eccodes_nb::Field;
using eccodes_nb::Reader;

auto make_field(const nb::bytes& msg) {
    std::string s{msg.c_str(), msg.size()};
    return Field{s};
}

NB_MODULE(_eccodes_nb, m) {
    m.def("make_field", &make_field);

    nb::class_<Field>(m, "Field")
        .def("get_values", &Field::get_values)
        .def("get_latitudes", &Field::get_latitudes)
        .def("get_longitudes", &Field::get_longitudes)
        .def("get_message", &Field::get_message)
        .def("metadata",
             nb::overload_cast<const std::string&>(&Field::metadata), "key"_a)
        .def("metadata",
             nb::overload_cast<const std::vector<std::string>&>(
                 &Field::metadata),
             "keys"_a)
        .def("override", &Field::override, "kwargs"_a);

    nb::class_<Reader>(m, "Reader")
        .def(nb::init<const std::filesystem::path&>())
        .def("next", &Reader::next)
        .def("set_definitions_path", &Reader::set_definitions_path,
             "definitions_path"_a);
}
