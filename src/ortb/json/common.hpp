#pragma once

#include <concepts>
#include <optional>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

#include <boost/pfr/core_name.hpp>

#include "errors.hpp"
#include "ortb/structs.hpp"

namespace adbidable::ortb::json::detail {

template <typename T>
struct Optional : std::false_type {};
template <typename T>
struct Optional<std::optional<T>> : std::true_type {
  using Value = T;
};

template <typename T>
struct Vector : std::false_type {};
template <typename T, typename Allocator>
struct Vector<std::vector<T, Allocator>> : std::true_type {
  using Value = T;
};

/// Required strings and arrays cannot be empty. Optional members are exempt.
template <typename T>
Result<void> validate_required(const T& value, const std::string& path) {
  if constexpr (std::same_as<T, std::string> || Vector<T>::value) {
    if (value.empty()) {
      return error_at(path, "required field must not be empty");
    }
  }
  return {};
}

/// Model-specific overloads enforce rules that depend on more than one field.
template <typename T>
Result<void> validate_object(const T&, const std::string&) {
  return {};
}

Result<void> validate_object(const structs::BidRequest& request,
                             const std::string& path);
Result<void> validate_object(const structs::Qty& quantity,
                             const std::string& path);

// OpenRTB aggregate member names are the JSON keys.
template <typename T, typename Operation>
Result<void> visit_fields(T& object, Operation operation) {
  Result<void> result;
  boost::pfr::for_each_field_with_name(
    object, [&](std::string_view name, auto& member) {
      if (result) {
        result = operation(name, member);
      }
    });
  return result;
}

} // namespace adbidable::ortb::json::detail
