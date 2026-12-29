#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "Channel.hpp"
#include "Data.hpp"
#include "Network.hpp"
#include "Producer.hpp"
#include "core/helpers/json.hpp"

namespace adbidable::ortb::structs {

struct Content {
  std::optional<std::string> id;
  std::optional<std::int64_t> episode;
  std::optional<std::string> title;
  std::optional<std::string> series;
  std::optional<std::string> season;
  std::optional<std::string> artist;
  std::optional<std::string> genre;
  std::optional<std::int64_t> gtax; // default 9
  std::optional<std::vector<std::string>> genres;
  std::optional<std::string> album;
  std::optional<std::string> isrc;
  std::optional<Producer> producer;
  std::optional<std::string> url;
  std::optional<std::int64_t> cattax; // default 1
  std::optional<std::vector<std::string>> cat;
  std::optional<std::int64_t> prodq;
  std::optional<std::int64_t> context;
  std::optional<std::string> contentrating;
  std::optional<std::string> userrating;
  std::optional<std::int64_t> qagmediarating;
  std::optional<std::string> keywords;
  std::optional<std::vector<std::string>> kwarray;
  std::optional<std::int64_t> livestream;
  std::optional<std::int64_t> sourcerelationship;
  std::optional<std::int64_t> len;
  std::optional<std::string> language;
  std::optional<std::string> langb;
  std::optional<std::int64_t> embeddable;
  std::optional<std::vector<Data>> data;
  std::optional<Network> network;
  std::optional<Channel> channel;
  std::optional<std::int64_t> realtime;
  std::optional<std::int64_t> firstbroadcast;
  std::optional<core::helpers::json::Value> ext;

  bool operator==(const Content&) const = default;
};

} // namespace adbidable::ortb::structs
