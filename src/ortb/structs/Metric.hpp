#pragma once

#include <optional>
#include <string>

#include "core/helpers/json.hpp"

namespace adbidable::ortb::structs {

struct Metric {
  std::string type;
  double value{};
  std::optional<std::string> vendor;
  std::optional<core::helpers::json::Value> ext;

  bool operator==(const Metric&) const = default;
};

} // namespace adbidable::ortb::structs
