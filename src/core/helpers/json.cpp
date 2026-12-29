#include <algorithm>
#include <cmath>
#include <expected>
#include <string>
#include <string_view>

#include <boost/json.hpp>

#include "json.hpp"

namespace adbidable::core::helpers::json {

// An overflowing exponent can produce infinity anywhere in the document.
static bool has_finite_numbers(const Value& value) {
  if (const auto* object = value.if_object()) {
    return std::ranges::all_of(*object, [](const auto& entry) {
      return has_finite_numbers(entry.value());
    });
  }
  if (const auto* array = value.if_array()) {
    return std::ranges::all_of(*array, has_finite_numbers);
  }
  return !value.is_double() || std::isfinite(value.as_double());
}

Result<Value> parse(std::string_view input) {
  if (input.empty()) {
    return std::unexpected(Error{"$", "empty JSON document"});
  }
  boost::json::parse_options options;
  options.max_depth = 1000;
  options.numbers = boost::json::number_precision::precise;
  boost::system::error_code error;
  auto document = boost::json::parse(input, error, {}, options);
  if (error) {
    return std::unexpected(Error{"$", error.message()});
  }
  if (!has_finite_numbers(document)) {
    return std::unexpected(Error{"$", "expected a finite number"});
  }
  return document;
}

std::string serialize(const Value& value) {
  return boost::json::serialize(value);
}

} // namespace adbidable::core::helpers::json
