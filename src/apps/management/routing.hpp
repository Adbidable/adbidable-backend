#pragma once

#include <functional>

#include <App.h>

#include "handlers/HealthHandler.hpp"
#include "handlers/UsersHandler.hpp"

namespace adbidable::apps::management {

template <typename Router>
void register_routes(Router& app, UsersHandler& users) {
  app.get("/health", HealthHandler::handle);
  app.get("/api/v1/users", std::bind_front(&UsersHandler::handle, &users));
}

extern template void register_routes(uWS::App& app, UsersHandler& users);

} // namespace adbidable::apps::management
