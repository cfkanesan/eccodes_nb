#include "field.h"

#include <Eigen/Core>
#include <algorithm>
#include <string>
#include <variant>

#include "eccodes.h"

using eccodes_nb::Array;
using eccodes_nb::Value;

namespace {
void check(int code) {
    if (code == CODES_SUCCESS) return;
    throw std::runtime_error(codes_get_error_message(code));
}

long get_long(const codes_handle *h, const std::string &key) {
    long result;
    check(codes_get_long(h, key.c_str(), &result));
    return result;
}

void set_long(codes_handle *h, const std::string &key, long value) {
    check(codes_set_long(h, key.c_str(), value));
}

double get_double(const codes_handle *h, const std::string &key) {
    double result;
    check(codes_get_double(h, key.c_str(), &result));
    return result;
}

void set_double(codes_handle *h, const std::string &key, double value) {
    check(codes_set_double(h, key.c_str(), value));
}

std::string get_bytes(const codes_handle *h, const std::string &key) {
    size_t length = 255;
    unsigned char result[length];
    check(codes_get_bytes(h, key.c_str(), result, &length));
    return {reinterpret_cast<char *>(result), length - 1};
}

void set_bytes(codes_handle *h, const std::string &key,
               const std::string &value) {
    auto buffer = reinterpret_cast<const unsigned char *>(value.c_str());
    auto length = value.length();
    check(codes_set_bytes(h, key.c_str(), buffer, &length));
}

std::string get_string(const codes_handle *h, const std::string &key) {
    size_t length = 255;
    char result[length];
    check(codes_get_string(h, key.c_str(), result, &length));
    return {result, length - 1};
}

void set_string(codes_handle *h, const std::string &key,
                const std::string &value) {
    auto length = value.length();
    check(codes_set_string(h, key.c_str(), value.c_str(), &length));
}

void set_key(codes_handle *h, const std::string &key, const Value &value) {
    int type;
    check(codes_get_native_type(h, key.c_str(), &type));

    if (type == CODES_TYPE_LONG) {
        set_long(h, key, std::get<long>(value));
        return;
    }
    if (type == CODES_TYPE_DOUBLE) {
        set_double(h, key, std::get<double>(value));
        return;
    }
    if (type == CODES_TYPE_BYTES) {
        set_bytes(h, key, std::get<std::string>(value));
        return;
    }
    if (type == CODES_TYPE_STRING) {
        set_string(h, key, std::get<std::string>(value));
        return;
    }

    std::stringstream ss;
    ss << "Unknown type for key: " << key << "(" << type << ")";
    throw std::runtime_error(ss.str());
}

Value get_key(const codes_handle *h, const std::string &key) {
    int type;
    check(codes_get_native_type(h, key.c_str(), &type));

    if (type == CODES_TYPE_BYTES) return get_bytes(h, key);
    if (type == CODES_TYPE_DOUBLE) return get_double(h, key);
    if (type == CODES_TYPE_LONG) return get_long(h, key);
    if (type == CODES_TYPE_STRING) return get_string(h, key);

    std::stringstream ss;
    ss << "Unknown type for key: " << key << "(" << type << ")";
    throw std::runtime_error(ss.str());
}

Array get_array(const codes_handle *h, const std::string &key) {
    size_t size = 0;
    check(codes_get_size(h, key.c_str(), &size));

    double values[size];
    check(codes_get_double_array(h, key.c_str(), values, &size));

    return Eigen::Map<Array>(values, size);
}

void set_array(codes_handle *h, const std::string &key, const Array &values) {
    check(codes_set_double_array(h, key.c_str(), values.data(), values.size()));
}

}  // namespace

namespace eccodes_nb {

Field::Field(const std::string &msg)
    : handle_(codes_handle_new_from_message_copy(nullptr, msg.data(),
                                                 msg.length())) {}

Field::Field(HandlePtr handle) : handle_(std::move(handle)) {}

void Field::set_values(const Array &values) {
    return set_array(handle_.get(), "values", values);
}

Array Field::get_values() { return get_array(handle_.get(), "values"); }

Array Field::get_latitudes() { return get_array(handle_.get(), "latitudes"); }

Array Field::get_longitudes() { return get_array(handle_.get(), "longitudes"); }

Value Field::metadata(const std::string &key) {
    return get_key(handle_.get(), key);
}

std::vector<Value> Field::metadata(const std::vector<std::string> &keys) {
    std::vector<Value> result;
    for (const auto &key : keys) result.push_back(get_key(handle_.get(), key));
    return result;
}

Field Field::override(const std::unordered_map<std::string, Value> &metadata) {
    HandlePtr handle(codes_handle_clone(handle_.get()));
    for (const auto &[key, value] : metadata) {
        set_key(handle.get(), key, value);
    }
    return {std::move(handle)};
}

std::string Field::get_message() {
    size_t size = 0;
    check(codes_get_message_size(handle_.get(), &size));
    char buffer[size];
    check(codes_get_message_copy(handle_.get(), buffer, &size));
    return {buffer, size};
}

}  // namespace eccodes_nb
