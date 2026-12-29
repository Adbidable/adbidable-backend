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

using core::helpers::json::Object;

template <typename T>
Result<T> decode(const Value& value, const std::string& path);

/// Read a schema-defined field into its C++ member, rejecting missing required
/// fields and reporting type errors at the nested JSON path.
template <typename Member>
Result<void> read_field(const Object& document, std::string_view name,
                        Member& member, const std::string& path) {
  const auto* value = document.if_contains(name);
  if (!value) {
    if constexpr (Optional<Member>::value) {
      return {};
    }
    return error_at(field_path(path, name), "required field is missing");
  }

  const auto child = field_path(path, name);
  return decode<Member>(*value, child)
    .and_then([&](Member&& decoded) -> Result<void> {
      if (auto valid = validate_required(decoded, child); !valid) {
        return valid;
      }
      member = std::move(decoded);
      return {};
    });
}

/// Decode known fields, ignore unknown fields for OpenRTB forward
/// compatibility, and validate relationships between the resulting object's
/// members.
template <typename T>
Result<T> decode_object(const Value& document, const std::string& path) {
  const auto* fields = document.if_object();
  if (fields == nullptr) {
    return error_at(path, "expected an object");
  }
  T object{};
  auto result = visit_fields(object, [&](std::string_view name, auto& member) {
    return read_field(*fields, name, member, path);
  });
  if (!result) {
    return std::unexpected(std::move(result.error()));
  }
  if (auto valid = validate_object(object, path); !valid) {
    return std::unexpected(std::move(valid.error()));
  }
  return object;
}

/// Recursively decode array elements, including their indexes in error paths.
template <typename T>
Result<T> decode_array(const Value& value, const std::string& path) {
  const auto* array = value.if_array();
  if (array == nullptr) {
    return error_at(path, "expected an array");
  }
  T elements;
  elements.reserve(array->size());
  for (std::size_t index = 0; index < array->size(); ++index) {
    auto element = decode<typename Vector<T>::Value>((*array)[index],
                                                     index_path(path, index));
    if (!element) {
      return std::unexpected(std::move(element.error()));
    }
    elements.push_back(std::move(*element));
  }
  return elements;
}

/// Dispatch JSON conversion by C++ type, preserving strict wire types instead
/// of allowing implicit numeric or string coercions.
template <typename T>
Result<T> decode(const Value& value, const std::string& path) {
  if constexpr (Optional<T>::value) {
    return decode<typename Optional<T>::Value>(value, path)
      .transform([](auto&& decoded) { return T{std::move(decoded)}; });
  } else if constexpr (Vector<T>::value) {
    return decode_array<T>(value, path);
  } else if constexpr (std::same_as<T, std::string>) {
    if (!value.is_string()) {
      return error_at(path, "expected a string");
    }
    return std::string(value.as_string());
  } else if constexpr (std::same_as<T, std::int64_t>) {
    if (!value.is_int64() && !value.is_uint64()) {
      return error_at(path, "expected a 64-bit integer");
    }
    auto number = value.try_to_number<T>();
    if (!number) {
      return error_at(path, "expected a 64-bit integer");
    }
    return *number;
  } else if constexpr (std::same_as<T, double>) {
    auto number = value.try_to_number<T>();
    if (!number || !std::isfinite(*number)) {
      return error_at(path, "expected a finite number");
    }
    return *number;
  } else if constexpr (std::same_as<T, Value>) {
    if (!value.is_object()) {
      return error_at(path, "expected an extension object");
    }
    return value;
  } else {
    return decode_object<T>(value, path);
  }
}

} // namespace adbidable::ortb::json::detail

namespace adbidable::ortb::json {

template <typename T>
Result<T> from_json(const Value& value) {
  return detail::decode<T>(value, "$");
}

#define ORTB_MODEL(Type)                                                       \
  template Result<structs::Type> from_json<structs::Type>(const Value&);
#include "models.inc"
#undef ORTB_MODEL

} // namespace adbidable::ortb::json
