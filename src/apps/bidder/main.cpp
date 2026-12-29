#include <iostream>

#include "core/helpers/env.hpp"
#include "dependencies.hpp"
#include "routing.hpp"

using namespace adbidable::apps;
using namespace adbidable::core::helpers;

int main() {
  const auto port = env::get_port("BIDDER_PORT");
  if (!port) {
    std::cerr << port.error() << '\n';
    return -1;
  }

  auto bid_request = bidder::make_bid_request_handler();
  uWS::App app;
  bidder::register_routes(app, bid_request);

  bool listening = false;
  app.listen(*port,
             [&listening](auto* socket) { listening = socket != nullptr; });
  if (!listening) {
    std::cerr << "Failed to listen on port " << *port << '\n';
    return -1;
  }
  app.run();
}
