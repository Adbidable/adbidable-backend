#pragma once

#include "core/http/http_handler.hpp"

namespace adbidable::apps::bidder {

namespace http = adbidable::core::http;

struct Handlers {
  http::Callback health_handler;
  http::Callback bid_request_handler;
};

[[nodiscard]] Handlers make_handlers();

} // namespace adbidable::apps::bidder
