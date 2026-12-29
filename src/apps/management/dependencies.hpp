#pragma once

#include "core/http/http_handler.hpp"

namespace adbidable::apps::management {

namespace http = adbidable::core::http;

struct Handlers {
  http::Callback health_handler;
  http::Callback users_handler;
};

[[nodiscard]] Handlers make_handlers();

} // namespace adbidable::apps::management
