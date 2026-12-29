#pragma once

#include "core/http/http_handler.hpp"

namespace adbidable::apps::management {

namespace http = adbidable::core::http;

class HealthHandler {
public:
  void handle(http::Response* response, http::Request* request) const;
};

} // namespace adbidable::apps::management
