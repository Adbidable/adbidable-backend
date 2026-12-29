#include "routing.hpp"
#include "dependencies.hpp"

namespace adbidable::apps::management {

void register_routes(http::Router& router) {
  const auto handlers = make_handlers();
  router.get("/health", handlers.health_handler);
  router.get("/api/v1/users", handlers.users_handler);
}

void register_routes(uWS::App& app) {
  http::UwsRouter router(app);
  register_routes(router);
}

} // namespace adbidable::apps::management
