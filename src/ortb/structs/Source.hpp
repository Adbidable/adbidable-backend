#pragma once

#include <cstdint>
#include <optional>
#include <string>

#include "SupplyChain.hpp"
#include "core/helpers/json.hpp"

namespace adbidable::ortb::structs {

struct Source {
  std::optional<std::int64_t> fd;
  std::optional<std::string> tid;
  std::optional<std::string> pchain;
  std::optional<SupplyChain> schain;
  std::optional<core::helpers::json::Value> ext;

  bool operator==(const Source&) const = default;
};

} // namespace adbidable::ortb::structs
