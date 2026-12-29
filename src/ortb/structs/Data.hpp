#pragma once

#include <optional>
#include <string>
#include <vector>

#include "Segment.hpp"
#include "core/helpers/json.hpp"

namespace adbidable::ortb::structs {

struct Data {
  std::optional<std::string> id;
  std::optional<std::string> name;
  std::optional<std::vector<std::string>> cids;
  std::optional<std::vector<Segment>> segment;
  std::optional<core::helpers::json::Value> ext;

  bool operator==(const Data&) const = default;
};

} // namespace adbidable::ortb::structs
