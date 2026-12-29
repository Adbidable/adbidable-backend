#pragma once

#include <cstdint>
#include <optional>
#include <string>

#include "core/helpers/json.hpp"

namespace adbidable::ortb::structs {

struct Qty {
  double multiplier{};
  std::optional<std::int64_t> sourcetype;
  std::optional<std::string> vendor;
  std::optional<core::helpers::json::Value> ext;

  bool operator==(const Qty&) const = default;
};

} // namespace adbidable::ortb::structs
