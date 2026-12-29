#pragma once

#include <cstdint>
#include <optional>
#include <vector>

#include "Deal.hpp"
#include "core/helpers/json.hpp"

namespace adbidable::ortb::structs {

struct Pmp {
  std::optional<std::int64_t> private_auction; // default 0
  std::optional<std::vector<Deal>> deals;
  std::optional<core::helpers::json::Value> ext;

  bool operator==(const Pmp&) const = default;
};

} // namespace adbidable::ortb::structs
