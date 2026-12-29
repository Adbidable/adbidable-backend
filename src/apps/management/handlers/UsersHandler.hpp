#pragma once

#include "core/http/http_handler.hpp"
#include "core/services/UsersService.hpp"

namespace adbidable::apps::management {

namespace http = adbidable::core::http;
namespace services = adbidable::core::services;

class UsersHandler {
public:
  explicit UsersHandler(services::UsersService service);

  void handle(http::Response* response, http::Request* request) const;

private:
  services::UsersService service_;
};

} // namespace adbidable::apps::management
