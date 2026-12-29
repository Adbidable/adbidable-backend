#include <cmath>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <utility>

#include "common.hpp"
#include "ortb/json.hpp"

namespace adbidable::ortb::json::detail {

using core::helpers::json::Array;
using core::helpers::json::Object;

template <typename T>
Result<Value> encode(const T& value, const std::string& path);

/// Write present fields only, preserving explicit zero values and empty arrays
/// while omitting disengaged optionals instead of emitting JSON null.
template <typename Member>
Result<void> write_field(Object& document, std::string_view name,
                         const Member& member, const std::string& path) {
  if constexpr (Optional<Member>::value) {
    if (!member) {
      return {};
    }
  }

  const auto child = field_path(path, name);
  if (auto valid = validate_required(member, child); !valid) {
    return valid;
  }
  return encode(member, child).transform([&](Value&& value) {
    document.emplace(name, std::move(value));
  });
}

/// Convert a model into a JSON object using the same field schema as decoding.
template <typename T>
Result<Value> encode_object(const T& object, const std::string& path) {
  if (auto valid = validate_object(object, path); !valid) {
    return std::unexpected(std::move(valid.error()));
  }
  Object document;
  auto result =
    visit_fields(object, [&](std::string_view name, const auto& member) {
      return write_field(document, name, member, path);
    });
  if (!result) {
    return std::unexpected(std::move(result.error()));
  }
  return Value(std::move(document));
}

template <typename T>
Result<Value> encode_array(const T& elements, const std::string& path) {
  Array array;
  array.reserve(elements.size());
  for (std::size_t index = 0; index < elements.size(); ++index) {
    auto element = encode(elements[index], index_path(path, index));
    if (!element) {
      return std::unexpected(std::move(element.error()));
    }
    array.push_back(std::move(*element));
  }
  return Value(std::move(array));
}

/// Recursively produce JSON values and validate numbers and extensions.
template <typename T>
Result<Value> encode(const T& value, const std::string& path) {
  if constexpr (Optional<T>::value) {
    return encode(*value, path);
  } else if constexpr (Vector<T>::value) {
    return encode_array(value, path);
  } else if constexpr (std::same_as<T, std::string> ||
                       std::same_as<T, std::int64_t>) {
    return Value(value);
  } else if constexpr (std::same_as<T, double>) {
    if (!std::isfinite(value)) {
      return error_at(path, "expected a finite number");
    }
    return Value(value);
  } else if constexpr (std::same_as<T, Value>) {
    if (!value.is_object()) {
      return error_at(path, "expected an extension object");
    }
    return value;
  } else {
    return encode_object(value, path);
  }
}

} // namespace adbidable::ortb::json::detail

namespace adbidable::ortb::json {

template <typename T>
Result<Value> to_json(const T& object) {
  return detail::encode(object, "$");
}

#define ORTB_MODEL(Type)                                                       \
  template Result<Value> to_json<structs::Type>(const structs::Type&);
#include "models.inc"
#undef ORTB_MODEL

} // namespace adbidable::ortb::json
