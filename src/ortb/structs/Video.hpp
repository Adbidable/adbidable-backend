#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "Banner.hpp"
#include "DurFloors.hpp"
#include "core/helpers/json.hpp"

namespace adbidable::ortb::structs {

struct Video {
  std::vector<std::string> mimes;
  std::optional<std::int64_t> minduration; // default 0
  std::optional<std::int64_t> maxduration;
  std::optional<std::int64_t> startdelay;
  std::optional<std::int64_t> maxseq;
  std::optional<std::int64_t> poddur;
  std::optional<std::vector<std::int64_t>> protocols;
  std::optional<std::int64_t> w;
  std::optional<std::int64_t> h;
  std::optional<std::string> podid;
  std::optional<std::int64_t> podseq; // default 0
  std::optional<std::vector<std::int64_t>> rqddurs;
  std::optional<std::int64_t> placement; // deprecated
  std::optional<std::int64_t> plcmt;
  std::optional<std::int64_t> linearity;
  std::optional<std::int64_t> skip;
  std::optional<std::int64_t> skipmin;   // default 0
  std::optional<std::int64_t> skipafter; // default 0
  std::optional<std::int64_t> sequence;  // default 0; deprecated
  std::optional<std::int64_t> slotinpod; // default 0
  std::optional<double> mincpmpersec;
  std::optional<std::vector<std::int64_t>> battr;
  std::optional<std::int64_t> maxextended;
  std::optional<std::int64_t> minbitrate;
  std::optional<std::int64_t> maxbitrate;
  std::optional<std::int64_t> boxingallowed; // default 1
  std::optional<std::vector<std::int64_t>> playbackmethod;
  std::optional<std::int64_t> playbackend;
  std::optional<std::vector<std::int64_t>> delivery;
  std::optional<std::int64_t> pos;
  std::optional<std::vector<Banner>> companionad;
  std::optional<std::vector<std::int64_t>> api;
  std::optional<std::vector<std::int64_t>> companiontype;
  std::optional<std::vector<std::int64_t>> poddedupe;
  std::optional<std::vector<DurFloors>> durfloors;
  std::optional<core::helpers::json::Value> ext;

  bool operator==(const Video&) const = default;
};

} // namespace adbidable::ortb::structs
