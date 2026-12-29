#pragma once

#include <cstddef>
#include <expected>
#include <string>
#include <string_view>
#include <utility>

#include "ortb/json.hpp"

namespace adbidable::ortb::json::detail {

inline std::unexpected<Error> error_at(const std::string& path,
                                       std::string message) {
  return std::unexpected(Error{path, std::move(message)});
}

inline std::string field_path(std::string path, std::string_view field) {
  path.push_back('.');
  path.append(field);
  return path;
}

inline std::string index_path(const std::string& path, std::size_t index) {
  return path + '[' + std::to_string(index) + ']';
}

} // namespace adbidable::ortb::json::detail
