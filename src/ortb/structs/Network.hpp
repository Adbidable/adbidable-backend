#pragma once

#include <optional>
#include <string>

#include "core/helpers/json.hpp"

namespace adbidable::ortb::structs {

struct Network {
  std::optional<std::string> id;
  std::optional<std::string> name;
  std::optional<std::string> domain;
  std::optional<core::helpers::json::Value> ext;

  bool operator==(const Network&) const = default;
};

} // namespace adbidable::ortb::structs
