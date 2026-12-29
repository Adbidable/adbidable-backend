#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "core/helpers/json.hpp"

namespace adbidable::ortb::structs {

struct Publisher {
  std::optional<std::string> id;
  std::optional<std::string> name;
  std::optional<std::int64_t> cattax; // default 1
  std::optional<std::vector<std::string>> cat;
  std::optional<std::string> domain;
  std::optional<core::helpers::json::Value> ext;

  bool operator==(const Publisher&) const = default;
};

} // namespace adbidable::ortb::structs
