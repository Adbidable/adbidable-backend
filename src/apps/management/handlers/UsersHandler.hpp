#pragma once

#include <string>
#include <utility>

#include "core/http/http_handler.hpp"
#include "core/services/UsersService.hpp"

namespace adbidable::apps::management {

namespace http = adbidable::core::http;
namespace services = adbidable::core::services;

class UsersHandler {
public:
  explicit UsersHandler(services::UsersService service)
      : service_(std::move(service)) {}

  http::HttpHandler handle;

  void respond(auto* response) const {
    const auto body = list_json();
    // clang-format off
    response
      ->writeHeader("Content-Type", "application/json")
      ->end(body);
    // clang-format on
  }

private:
  [[nodiscard]] std::string list_json() const;

  services::UsersService service_;
};

} // namespace adbidable::apps::management
