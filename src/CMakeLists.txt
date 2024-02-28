nanobind_add_module(_eccodes_nb
    STABLE_ABI
    module.cpp
    field.h
    field.cpp
    reader.h
    reader.cpp
)

target_link_libraries(_eccodes_nb PRIVATE eccodes Eigen3::Eigen)

target_compile_features(_eccodes_nb PUBLIC cxx_std_17)

install(TARGETS _eccodes_nb LIBRARY DESTINATION eccodes_nb)

set_target_properties(_eccodes_nb PROPERTIES
    INSTALL_RPATH "$ORIGIN/lib"
)
