#include "reader.h"

#include "eccodes.h"

namespace {
void check(int code) {
    if (code == CODES_SUCCESS) return;
    throw std::runtime_error(codes_get_error_message(code));
}
}  // namespace

namespace eccodes_nb {
Reader::Reader(const std::filesystem::path& infile) {
    fh_ = fopen(infile.c_str(), "r");
    if (!fh_) throw std::runtime_error("Unable to open file");
}

Reader::~Reader() {
    if (fh_) fclose(fh_);
}

std::optional<Field> Reader::next() {
    int err = 0;
    HandlePtr h(codes_grib_handle_new_from_file(nullptr, fh_, &err));
    check(err);
    if (h) return {Field(std::move(h))};
    return {};
}

void Reader::set_definitions_path(const std::string& definitions_path) {
    codes_context_set_definitions_path(nullptr, definitions_path.c_str());
}
}  // namespace eccodes_nb
