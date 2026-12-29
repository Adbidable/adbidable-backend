#pragma once

#include "core/http/http_handler.hpp"
#include "core/http/status_codes.hpp"

namespace adbidable::apps::bidder {

namespace http = adbidable::core::http;

class BidHandler {
public:
  /// Acknowledge bid and auction requests with HTTP 204 until bidding is
  /// implemented.
  static http::HttpHandler handle;

  static void respond(auto* response) {
    // clang-format off
    response
      ->writeStatus(http::status::NoContent)
      ->end();
    // clang-format on
  }
};

} // namespace adbidable::apps::bidder
