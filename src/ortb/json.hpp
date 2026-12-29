#pragma once

#include <string>
#include <string_view>

#include "core/helpers/json.hpp"

namespace adbidable::ortb::json {

using core::helpers::json::Error;
using core::helpers::json::Result;
using core::helpers::json::Value;

template <typename T>
[[nodiscard]] Result<T> from_json(const Value& value);

template <typename T>
[[nodiscard]] Result<Value> to_json(const T& object);

[[nodiscard]] inline std::string serialize_document(const Value& value) {
  return core::helpers::json::serialize(value);
}

template <typename T>
[[nodiscard]] Result<T> parse(std::string_view input) {
  return core::helpers::json::parse(input).and_then(from_json<T>);
}

template <typename T>
[[nodiscard]] Result<std::string> serialize(const T& object) {
  return to_json(object).transform(serialize_document);
}

} // namespace adbidable::ortb::json
