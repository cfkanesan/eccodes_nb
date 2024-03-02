#pragma once

#include <Eigen/Core>
#include <string>
#include <variant>

#include "eccodes.h"
#include "types.h"

namespace eccodes_nb {

class Field {
   public:
    Field(const std::string &msg);
    Field(HandlePtr handle);

    Field override(const std::unordered_map<std::string, Value> &metadata);

    Value metadata(const std::string &key);
    std::vector<Value> metadata(const std::vector<std::string> &keys);

    Array get_longitudes();
    Array get_latitudes();
    Array get_values();

    void set_values(const Array &values);

    std::string get_message();

   private:
    HandlePtr handle_;
};
}  // namespace eccodes_nb
