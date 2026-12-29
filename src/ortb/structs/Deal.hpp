#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "DurFloors.hpp"
#include "core/helpers/json.hpp"

namespace adbidable::ortb::structs {

struct Deal {
  std::string id;
  std::optional<double> bidfloor;         // default 0
  std::optional<std::string> bidfloorcur; // default "USD"
  std::optional<std::int64_t> at;
  std::optional<std::vector<std::string>> wseat;
  std::optional<std::vector<std::string>> wadomain;
  std::optional<std::int64_t> guar; // default 0
  std::optional<double> mincpmpersec;
  std::optional<std::vector<DurFloors>> durfloors;
  std::optional<core::helpers::json::Value> ext;

  bool operator==(const Deal&) const = default;
};

} // namespace adbidable::ortb::structs
