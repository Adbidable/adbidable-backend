#include "http_handler.hpp"

namespace adbidable::core::http {

static_assert(requires(uWS::App& app, HttpHandler& handler) {
  app.get("/", handler);
  app.post("/", handler);
});

} // namespace adbidable::core::http
