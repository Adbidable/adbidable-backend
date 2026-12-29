#pragma once

#include <cstdint>
#include <optional>

#include "core/helpers/json.hpp"

namespace adbidable::ortb::structs {

struct RefSettings {
  std::optional<std::int64_t> reftype; // default 0
  std::optional<std::int64_t> minint;
  std::optional<core::helpers::json::Value> ext;

  bool operator==(const RefSettings&) const = default;
};

} // namespace adbidable::ortb::structs
