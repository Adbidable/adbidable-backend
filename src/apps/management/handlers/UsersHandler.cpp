#include <string>

#include "UsersHandler.hpp"
#include "core/helpers/json.hpp"

namespace adbidable::apps::management {

namespace json = adbidable::core::helpers::json;

void UsersHandler::handle(uWS::HttpResponse<false>* response,
                          uWS::HttpRequest*) {
  respond(response);
}

std::string UsersHandler::list_json() const {
  json::Value result;
  auto& users = result.emplace_array();
  for (const auto& user : service_.list()) {
    users.push_back({
      {"id", user.id},
      {"email", user.email},
      {"first_name", user.first_name},
      {"last_name", user.last_name},
      {"role", user.role_label()},
      {"active", user.active},
      {"deleted", user.deleted},
    });
  }
  return json::serialize(result);
}

} // namespace adbidable::apps::management
