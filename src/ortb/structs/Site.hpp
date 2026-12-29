#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "Content.hpp"
#include "Publisher.hpp"
#include "core/helpers/json.hpp"

namespace adbidable::ortb::structs {

struct Site {
  std::optional<std::string> id;
  std::optional<std::string> name;
  std::optional<std::string> domain;
  std::optional<std::int64_t> cattax; // default 1
  std::optional<std::vector<std::string>> cat;
  std::optional<std::vector<std::string>> sectioncat;
  std::optional<std::vector<std::string>> pagecat;
  std::optional<std::string> page;
  std::optional<std::string> ref;
  std::optional<std::string> search;
  std::optional<std::int64_t> mobile;
  std::optional<std::int64_t> privacypolicy;
  std::optional<Publisher> publisher;
  std::optional<Content> content;
  std::optional<std::string> keywords;
  std::optional<std::vector<std::string>> kwarray;
  std::optional<std::string> inventorypartnerdomain;
  std::optional<core::helpers::json::Value> ext;

  bool operator==(const Site&) const = default;
};

} // namespace adbidable::ortb::structs
