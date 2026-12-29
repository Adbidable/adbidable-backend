#pragma once

#include <cstdint>
#include <optional>
#include <vector>

#include "RefSettings.hpp"
#include "core/helpers/json.hpp"

namespace adbidable::ortb::structs {

struct Refresh {
  std::optional<std::vector<RefSettings>> refsettings;
  std::optional<std::int64_t> count;
  std::optional<core::helpers::json::Value> ext;

  bool operator==(const Refresh&) const = default;
};

} // namespace adbidable::ortb::structs
