#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "Audio.hpp"
#include "Banner.hpp"
#include "Metric.hpp"
#include "Native.hpp"
#include "Pmp.hpp"
#include "Qty.hpp"
#include "Refresh.hpp"
#include "Video.hpp"
#include "core/helpers/json.hpp"

namespace adbidable::ortb::structs {

struct Imp {
  std::string id;
  std::optional<std::vector<Metric>> metric;
  std::optional<Banner> banner;
  std::optional<Video> video;
  std::optional<Audio> audio;
  std::optional<Native> native;
  std::optional<Pmp> pmp;
  std::optional<std::string> displaymanager;
  std::optional<std::string> displaymanagerver;
  std::optional<std::int64_t> instl; // default 0
  std::optional<std::string> tagid;
  std::optional<double> bidfloor;         // default 0
  std::optional<std::string> bidfloorcur; // default "USD"
  std::optional<std::int64_t> clickbrowser;
  std::optional<std::int64_t> secure;
  std::optional<std::vector<std::string>> iframebuster;
  std::optional<std::int64_t> rwdd; // default 0
  std::optional<std::int64_t> ssai; // default 0
  std::optional<std::int64_t> exp;
  std::optional<Qty> qty;
  std::optional<double> dt;
  std::optional<Refresh> refresh;
  std::optional<core::helpers::json::Value> ext;

  bool operator==(const Imp&) const = default;
};

} // namespace adbidable::ortb::structs
