#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "core/helpers/json.hpp"

namespace adbidable::ortb::structs {

struct Regs {
  std::optional<std::int64_t> coppa;
  std::optional<std::int64_t> gdpr;
  std::optional<std::string> us_privacy;
  std::optional<std::string> gpp;
  std::optional<std::vector<std::int64_t>> gpp_sid;
  std::optional<core::helpers::json::Value> ext;

  bool operator==(const Regs&) const = default;
};

} // namespace adbidable::ortb::structs
