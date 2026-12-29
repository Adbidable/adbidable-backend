#pragma once

#include <cstdint>
#include <optional>
#include <string>

#include "Geo.hpp"
#include "UserAgent.hpp"
#include "core/helpers/json.hpp"

namespace adbidable::ortb::structs {

struct Device {
  std::optional<Geo> geo;
  std::optional<std::int64_t> dnt;
  std::optional<std::int64_t> lmt;
  std::optional<std::string> ua;
  std::optional<UserAgent> sua;
  std::optional<std::string> ip;
  std::optional<std::string> ipv6;
  std::optional<std::int64_t> devicetype;
  std::optional<std::string> make;
  std::optional<std::string> model;
  std::optional<std::string> os;
  std::optional<std::string> osv;
  std::optional<std::string> hwv;
  std::optional<std::int64_t> h;
  std::optional<std::int64_t> w;
  std::optional<std::int64_t> ppi;
  std::optional<double> pxratio;
  std::optional<std::int64_t> js;
  std::optional<std::int64_t> geofetch;
  std::optional<std::string> flashver;
  std::optional<std::string> language;
  std::optional<std::string> langb;
  std::optional<std::string> carrier;
  std::optional<std::string> mccmnc;
  std::optional<std::int64_t> connectiontype;
  std::optional<std::string> ifa;
  std::optional<std::string> didsha1;  // deprecated
  std::optional<std::string> didmd5;   // deprecated
  std::optional<std::string> dpidsha1; // deprecated
  std::optional<std::string> dpidmd5;  // deprecated
  std::optional<std::string> macsha1;  // deprecated
  std::optional<std::string> macmd5;   // deprecated
  std::optional<core::helpers::json::Value> ext;

  bool operator==(const Device&) const = default;
};

} // namespace adbidable::ortb::structs
