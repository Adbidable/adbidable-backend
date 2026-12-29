#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "SeatBid.hpp"
#include "core/helpers/json.hpp"

namespace adbidable::ortb::structs {

struct BidResponse {
  std::string id;
  std::optional<std::vector<SeatBid>> seatbid;
  std::optional<std::string> bidid;
  std::optional<std::string> cur; // default "USD"
  std::optional<std::string> customdata;
  std::optional<std::int64_t> nbr;
  std::optional<core::helpers::json::Value> ext;

  bool operator==(const BidResponse&) const = default;
};

} // namespace adbidable::ortb::structs
