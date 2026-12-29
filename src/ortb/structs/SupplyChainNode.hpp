#pragma once

#include <cstdint>
#include <optional>
#include <string>

#include "core/helpers/json.hpp"

namespace adbidable::ortb::structs {

struct SupplyChainNode {
  std::string asi;
  std::string sid;
  std::optional<std::string> rid;
  std::optional<std::string> name;
  std::optional<std::string> domain;
  std::optional<std::int64_t> hp;
  std::optional<core::helpers::json::Value> ext;

  bool operator==(const SupplyChainNode&) const = default;
};

} // namespace adbidable::ortb::structs
