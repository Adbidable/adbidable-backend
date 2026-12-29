#include <string>
#include <utility>
#include <vector>

#include "UsersHandler.hpp"
#include "core/helpers/json.hpp"

namespace adbidable::apps::management {
namespace {

namespace json = adbidable::core::helpers::json;

std::string serialize_users(const std::vector<core::structs::User>& users) {
  json::Value result;
  auto& array = result.emplace_array();
  for (const auto& user : users) {
    array.push_back({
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

} // namespace

UsersHandler::UsersHandler(services::UsersService service)
    : service_(std::move(service)) {}

void UsersHandler::handle(http::Response* response, http::Request*) const {
  const auto body = serialize_users(service_.list());
  // clang-format off
  response
    ->writeHeader("Content-Type", "application/json")
    ->end(body);
  // clang-format on
}

} // namespace adbidable::apps::management
