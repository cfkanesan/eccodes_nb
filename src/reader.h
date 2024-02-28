#pragma once

#include <filesystem>
#include <optional>

#include "field.h"

namespace eccodes_nb {
class Reader {
   public:
    Reader(const std::filesystem::path& infile);
    virtual ~Reader();

    std::optional<Field> next();
    void set_definitions_path(const std::string& definitions_path);

   private:
    FILE* fh_;
};
}  // namespace eccodes_nb