#pragma once

#include <memory>
#include <variant>

#include "Eigen/Core"
#include "eccodes.h"

namespace eccodes_nb {

struct HandleDeleter {
    void operator()(codes_handle *h) { codes_handle_delete(h); }
};

using HandlePtr = std::unique_ptr<codes_handle, HandleDeleter>;
using Array = Eigen::Array<double, 1, Eigen::Dynamic>;
using Value = std::variant<std::string, double, long>;

}  // namespace eccodes_nb
