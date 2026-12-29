#include <iostream>

#include "core/helpers/env.hpp"
#include "routing.hpp"

using namespace adbidable::apps;
using namespace adbidable::core::helpers;

int main() {
  const auto port = env::get_port("BIDDER_PORT");
  if (!port) {
    std::cerr << port.error() << '\n';
    return -1;
  }

  uWS::App app;
  bidder::register_routes(app);

  bool listening = false;
  app.listen(*port,
             [&listening](auto* socket) { listening = socket != nullptr; });
  if (!listening) {
    std::cerr << "Failed to listen on port " << *port << '\n';
    return -1;
  }
  app.run();
}
