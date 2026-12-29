#pragma once

#include <optional>
#include <string>

#include "core/helpers/json.hpp"

namespace adbidable::ortb::structs {

struct Segment {
  std::optional<std::string> id;
  std::optional<std::string> name;
  std::optional<std::string> value;
  std::optional<core::helpers::json::Value> ext;

  bool operator==(const Segment&) const = default;
};

} // namespace adbidable::ortb::structs
