#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "Format.hpp"
#include "core/helpers/json.hpp"

namespace adbidable::ortb::structs {

struct Banner {
  std::optional<std::vector<Format>> format;
  std::optional<std::int64_t> w;
  std::optional<std::int64_t> h;
  std::optional<std::vector<std::int64_t>> btype;
  std::optional<std::vector<std::int64_t>> battr;
  std::optional<std::int64_t> pos;
  std::optional<std::vector<std::string>> mimes;
  std::optional<std::int64_t> topframe;
  std::optional<std::vector<std::int64_t>> expdir;
  std::optional<std::vector<std::int64_t>> api;
  std::optional<std::string> id;
  std::optional<std::int64_t> vcm;
  std::optional<core::helpers::json::Value> ext;

  bool operator==(const Banner&) const = default;
};

} // namespace adbidable::ortb::structs
