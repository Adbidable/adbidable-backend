#pragma once

#include <cstdint>
#include <optional>
#include <string>

#include "core/helpers/json.hpp"

namespace adbidable::ortb::structs {

struct Geo {
  std::optional<double> lat;
  std::optional<double> lon;
  std::optional<std::int64_t> type;
  std::optional<std::int64_t> accuracy;
  std::optional<std::int64_t> lastfix;
  std::optional<std::int64_t> ipservice;
  std::optional<std::string> country;
  std::optional<std::string> region;
  std::optional<std::string> regionfips104;
  std::optional<std::string> metro;
  std::optional<std::string> city;
  std::optional<std::string> zip;
  std::optional<std::int64_t> utcoffset;
  std::optional<core::helpers::json::Value> ext;

  bool operator==(const Geo&) const = default;
};

} // namespace adbidable::ortb::structs
