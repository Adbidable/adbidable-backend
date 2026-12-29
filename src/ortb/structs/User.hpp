#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "Data.hpp"
#include "EID.hpp"
#include "Geo.hpp"
#include "core/helpers/json.hpp"

namespace adbidable::ortb::structs {

struct User {
  std::optional<std::string> id;
  std::optional<std::string> buyeruid;
  std::optional<std::int64_t> yob;   // deprecated
  std::optional<std::string> gender; // deprecated
  std::optional<std::string> keywords;
  std::optional<std::vector<std::string>> kwarray;
  std::optional<std::string> customdata;
  std::optional<Geo> geo;
  std::optional<std::vector<Data>> data;
  std::optional<std::string> consent;
  std::optional<std::vector<EID>> eids;
  std::optional<core::helpers::json::Value> ext;

  bool operator==(const User&) const = default;
};

} // namespace adbidable::ortb::structs
