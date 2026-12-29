#include "HealthHandler.hpp"

namespace adbidable::apps::bidder {

void HealthHandler::handle(http::Response* response, http::Request*) const {
  // clang-format off
  response
    ->writeHeader("Content-Type", "application/json")
    ->end(R"({"status":"ok"})");
  // clang-format on
}

} // namespace adbidable::apps::bidder
