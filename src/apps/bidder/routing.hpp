#pragma once

#include <functional>

#include <App.h>

#include "handlers/BidHandler.hpp"
#include "handlers/BidRequestHandler.hpp"
#include "handlers/HealthHandler.hpp"

namespace adbidable::apps::bidder {

template <typename Router>
void register_routes(Router& app, BidRequestHandler& bid_request) {
  app.get("/health", HealthHandler::handle);
  app.post("/ortb/bid/:hash/request",
           std::bind_front(&BidRequestHandler::handle, &bid_request));
  app.post("/ortb/bid/:hash", BidHandler::handle);
  app.post("/ortb/auction/:hash", BidHandler::handle);
  app.post("/ortb2/bid/:hash", BidHandler::handle);
  app.post("/ortb2/auction/:hash", BidHandler::handle);
}

extern template void register_routes(uWS::App& app,
                                     BidRequestHandler& bid_request);

} // namespace adbidable::apps::bidder
