#pragma once

#include <expected>
#include <string>
#include <string_view>

#include <boost/json/value.hpp>

namespace adbidable::core::helpers::json {

using Value = boost::json::value;
using Object = boost::json::object;
using Array = boost::json::array;

struct Error {
  std::string path;
  std::string message;
};

template <typename T>
using Result = std::expected<T, Error>;

/// Parse one document, keeping the last duplicate key and rejecting overflow.
[[nodiscard]] Result<Value> parse(std::string_view input);

[[nodiscard]] std::string serialize(const Value& value);

} // namespace adbidable::core::helpers::json
