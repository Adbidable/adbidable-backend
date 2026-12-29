#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "core/helpers/json.hpp"

namespace adbidable::ortb::structs {

struct Native {
  std::string request;
  std::optional<std::string> ver;
  std::optional<std::vector<std::int64_t>> api;
  std::optional<std::vector<std::int64_t>> battr;
  std::optional<core::helpers::json::Value> ext;

  bool operator==(const Native&) const = default;
};

} // namespace adbidable::ortb::structs
