#include <iostream>

#include <App.h>

#include "core/helpers/env.hpp"
#include "dependencies.hpp"
#include "routing.hpp"

using namespace adbidable::apps;
using namespace adbidable::core::helpers;

int main() {
  const auto port = env::get_port("MANAGEMENT_PORT");
  if (!port) {
    std::cerr << port.error() << '\n';
    return -1;
  }

  auto users = management::make_users_handler();
  uWS::App app;
  management::register_routes(app, users);

  bool listening = false;
  app.listen("0.0.0.0", *port, LIBUS_LISTEN_EXCLUSIVE_PORT,
             [&listening](auto* socket) { listening = socket != nullptr; });
  if (!listening) {
    std::cerr << "Failed to listen on port " << *port << '\n';
    return -1;
  }
  app.run();
}
