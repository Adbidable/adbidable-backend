#include <string>

#include <gtest/gtest.h>

#include "core/helpers/json.hpp"
#include "support/HttpClient.hpp"
#include "support/ServerProcess.hpp"

namespace adbidable::tests {

namespace json = adbidable::core::helpers::json;

TEST(ManagementDependenciesTest, ListsUsersOnRepeatedRequests) {
  const auto port = available_port();
  ServerProcess server(APP_EXECUTABLE, {}, std::to_string(port));
  const HttpClient client(port);
  ASSERT_NO_FATAL_FAILURE(client.check_health(server));

  const auto response = client.get("/api/v1/users");
  ASSERT_EQ(response.result_int(), 200);
  EXPECT_EQ(response["Content-Type"], "application/json");
  const auto users = json::parse(response.body()).value();
  ASSERT_TRUE(users.is_array());
  ASSERT_EQ(users.as_array().size(), 2);
  EXPECT_EQ(users.at(0).at("id"), 1);
  EXPECT_EQ(users.at(0).at("email"), "alex@example.com");
  EXPECT_EQ(users.at(0).at("role"), "admin");
  EXPECT_EQ(users.at(1).at("email"), "sam@example.com");
  EXPECT_EQ(users.at(1).at("role"), "none");
  EXPECT_EQ(client.get("/api/v1/users").body(), response.body());
}

} // namespace adbidable::tests
