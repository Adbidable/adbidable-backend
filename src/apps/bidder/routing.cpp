#include "routing.hpp"
#include "dependencies.hpp"

namespace adbidable::apps::bidder {

void register_routes(http::Router& router) {
  const auto handlers = make_handlers();
  router.get("/health", handlers.health_handler);
  router.post("/ortb/bid/:hash/request", handlers.bid_request_handler);
  router.post("/ortb/bid/:hash", handlers.bid_request_handler);
  router.post("/ortb/auction/:hash", handlers.bid_request_handler);
  router.post("/ortb2/bid/:hash", handlers.bid_request_handler);
  router.post("/ortb2/auction/:hash", handlers.bid_request_handler);
}

void register_routes(uWS::App& app) {
  http::UwsRouter router(app);
  register_routes(router);
}

} // namespace adbidable::apps::bidder
