#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "core/helpers/json.hpp"

namespace adbidable::ortb::structs {

struct Bid {
  std::string id;
  std::string impid;
  double price{};
  std::optional<std::string> nurl;
  std::optional<std::string> burl;
  std::optional<std::string> lurl;
  std::optional<std::string> adm;
  std::optional<std::string> adid;
  std::optional<std::vector<std::string>> adomain;
  std::optional<std::string> bundle;
  std::optional<std::string> iurl;
  std::optional<std::string> cid;
  std::optional<std::string> crid;
  std::optional<std::string> tactic;
  std::optional<std::int64_t> cattax; // default 1
  std::optional<std::vector<std::string>> cat;
  std::optional<std::vector<std::int64_t>> attr;
  std::optional<std::vector<std::int64_t>> apis;
  std::optional<std::int64_t> api; // deprecated
  std::optional<std::int64_t> protocol;
  std::optional<std::int64_t> qagmediarating;
  std::optional<std::string> language;
  std::optional<std::string> langb;
  std::optional<std::string> dealid;
  std::optional<std::int64_t> w;
  std::optional<std::int64_t> h;
  std::optional<std::int64_t> wratio;
  std::optional<std::int64_t> hratio;
  std::optional<std::int64_t> exp;
  std::optional<std::int64_t> dur;
  std::optional<std::int64_t> mtype;
  std::optional<std::int64_t> slotinpod; // default 0
  std::optional<core::helpers::json::Value> ext;

  bool operator==(const Bid&) const = default;
};

} // namespace adbidable::ortb::structs
