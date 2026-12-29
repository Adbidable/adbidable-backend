#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "SupplyChainNode.hpp"
#include "core/helpers/json.hpp"

namespace adbidable::ortb::structs {

struct SupplyChain {
  std::string ver;
  std::int64_t complete{};
  std::vector<SupplyChainNode> nodes;
  std::optional<core::helpers::json::Value> ext;

  bool operator==(const SupplyChain&) const = default;
};

} // namespace adbidable::ortb::structs
