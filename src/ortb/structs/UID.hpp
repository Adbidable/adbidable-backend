#pragma once

#include <cstdint>
#include <optional>
#include <string>

#include "core/helpers/json.hpp"

namespace adbidable::ortb::structs {

struct UID {
  std::optional<std::string> id;
  std::optional<std::int64_t> atype;
  std::optional<core::helpers::json::Value> ext;

  bool operator==(const UID&) const = default;
};

} // namespace adbidable::ortb::structs
