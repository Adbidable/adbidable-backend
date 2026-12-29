#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "Content.hpp"
#include "Publisher.hpp"
#include "core/helpers/json.hpp"

namespace adbidable::ortb::structs {

struct DOOH {
  std::optional<std::string> id;
  std::optional<std::string> name;
  std::optional<std::vector<std::string>> venuetype;
  std::optional<std::int64_t> venuetypetax; // default 1
  std::optional<Publisher> publisher;
  std::optional<std::string> domain;
  std::optional<std::string> keywords;
  std::optional<Content> content;
  std::optional<core::helpers::json::Value> ext;

  bool operator==(const DOOH&) const = default;
};

} // namespace adbidable::ortb::structs
