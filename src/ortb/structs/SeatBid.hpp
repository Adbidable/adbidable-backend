#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "Bid.hpp"
#include "core/helpers/json.hpp"

namespace adbidable::ortb::structs {

struct SeatBid {
  std::vector<Bid> bid;
  std::optional<std::string> seat;
  std::optional<std::int64_t> group; // default 0
  std::optional<core::helpers::json::Value> ext;

  bool operator==(const SeatBid&) const = default;
};

} // namespace adbidable::ortb::structs
