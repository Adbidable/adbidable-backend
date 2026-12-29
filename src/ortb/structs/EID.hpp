#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "UID.hpp"
#include "core/helpers/json.hpp"

namespace adbidable::ortb::structs {

struct EID {
  std::optional<std::string> inserter;
  std::optional<std::string> source;
  std::optional<std::string> matcher;
  std::optional<std::int64_t> mm;
  std::optional<std::vector<UID>> uids;
  std::optional<core::helpers::json::Value> ext;

  bool operator==(const EID&) const = default;
};

} // namespace adbidable::ortb::structs
