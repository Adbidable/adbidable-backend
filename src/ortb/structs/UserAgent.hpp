#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "BrandVersion.hpp"
#include "core/helpers/json.hpp"

namespace adbidable::ortb::structs {

struct UserAgent {
  std::optional<std::vector<BrandVersion>> browsers;
  std::optional<BrandVersion> platform;
  std::optional<std::int64_t> mobile;
  std::optional<std::string> architecture;
  std::optional<std::string> bitness;
  std::optional<std::string> model;
  std::optional<std::int64_t> source; // default 0
  std::optional<core::helpers::json::Value> ext;

  bool operator==(const UserAgent&) const = default;
};

} // namespace adbidable::ortb::structs
