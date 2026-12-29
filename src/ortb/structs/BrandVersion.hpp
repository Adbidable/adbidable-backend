#pragma once

#include <optional>
#include <string>
#include <vector>

#include "core/helpers/json.hpp"

namespace adbidable::ortb::structs {

struct BrandVersion {
  std::string brand;
  std::optional<std::vector<std::string>> version;
  std::optional<core::helpers::json::Value> ext;

  bool operator==(const BrandVersion&) const = default;
};

} // namespace adbidable::ortb::structs
