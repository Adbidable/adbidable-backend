#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "App.hpp"
#include "DOOH.hpp"
#include "Device.hpp"
#include "Imp.hpp"
#include "Regs.hpp"
#include "Site.hpp"
#include "Source.hpp"
#include "User.hpp"
#include "core/helpers/json.hpp"

namespace adbidable::ortb::structs {

struct BidRequest {
  std::string id;
  std::vector<Imp> imp;
  std::optional<Site> site;
  std::optional<App> app;
  std::optional<DOOH> dooh;
  std::optional<Device> device;
  std::optional<User> user;
  std::optional<std::int64_t> test; // default 0
  std::optional<std::int64_t> at;   // default 2
  std::optional<std::int64_t> tmax;
  std::optional<std::vector<std::string>> wseat;
  std::optional<std::vector<std::string>> bseat;
  std::optional<std::int64_t> allimps; // default 0
  std::optional<std::vector<std::string>> cur;
  std::optional<std::vector<std::string>> wlang;
  std::optional<std::vector<std::string>> wlangb;
  std::optional<std::vector<std::string>> acat;
  std::optional<std::vector<std::string>> bcat;
  std::optional<std::int64_t> cattax; // default 1
  std::optional<std::vector<std::string>> badv;
  std::optional<std::vector<std::string>> bapp;
  std::optional<Source> source;
  std::optional<Regs> regs;
  std::optional<core::helpers::json::Value> ext;

  bool operator==(const BidRequest&) const = default;
};

} // namespace adbidable::ortb::structs
