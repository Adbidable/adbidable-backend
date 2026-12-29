#pragma once

#include <cstdint>
#include <optional>

#include "core/helpers/json.hpp"

namespace adbidable::ortb::structs {

struct Format {
  std::optional<std::int64_t> w;
  std::optional<std::int64_t> h;
  std::optional<std::int64_t> wratio;
  std::optional<std::int64_t> hratio;
  std::optional<std::int64_t> wmin;
  std::optional<core::helpers::json::Value> ext;

  bool operator==(const Format&) const = default;
};

} // namespace adbidable::ortb::structs
