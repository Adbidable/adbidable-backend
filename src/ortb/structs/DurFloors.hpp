#pragma once

#include <cstdint>
#include <optional>

#include "core/helpers/json.hpp"

namespace adbidable::ortb::structs {

struct DurFloors {
  std::optional<std::int64_t> mindur;
  std::optional<std::int64_t> maxdur;
  std::optional<double> bidfloor; // default 0
  std::optional<core::helpers::json::Value> ext;

  bool operator==(const DurFloors&) const = default;
};

} // namespace adbidable::ortb::structs
