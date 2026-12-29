#pragma once

#include "core/http/http_handler.hpp"

namespace adbidable::apps::management {

namespace http = adbidable::core::http;

class HealthHandler {
public:
  /// Report application availability with an HTTP 200 JSON response.
  static http::HttpHandler handle;

  static void respond(auto* response) {
    // clang-format off
    response
      ->writeHeader("Content-Type", "application/json")
      ->end(R"({"status":"ok"})");
    // clang-format on
  }
};

} // namespace adbidable::apps::management
