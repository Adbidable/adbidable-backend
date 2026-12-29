#include <memory>
#include <utility>
#include <vector>

#include <gmock/gmock.h>

#include "apps/management/handlers/UsersHandler.hpp"
#include "core/helpers/json.hpp"
#include "mocks/http/MockRequest.hpp"
#include "mocks/http/MockResponse.hpp"
#include "mocks/repositories/MockUsersRepository.hpp"

namespace adbidable::apps::management {

namespace json = adbidable::core::helpers::json;

using core::structs::User;

TEST(UsersHandlerTest, ReturnsUserFieldsAndEscapesNames) {
  auto user = User::create(9, "test@example.com", "A\"B", "Smith");
  user.active = false;
  user.deleted = true;
  auto repository = std::make_unique<tests::mocks::MockUsersRepository>();
  EXPECT_CALL(*repository, list())
    .WillOnce(testing::Return(std::vector<User>{user}));
  const UsersHandler handler{
    core::services::UsersService{std::move(repository)}};
  tests::mocks::MockRequest request;
  tests::mocks::MockResponse response;
  handler.handle(&response, &request);

  EXPECT_EQ(response.responses, 1);
  EXPECT_EQ(response.status, "200 OK");
  EXPECT_EQ(response.headers.at("Content-Type"), "application/json");
  const json::Array expected = {{
    {"id", 9},
    {"email", "test@example.com"},
    {"first_name", "A\"B"},
    {"last_name", "Smith"},
    {"role", "none"},
    {"active", false},
    {"deleted", true},
  }};
  EXPECT_EQ(json::parse(response.body).value(), expected);
}

TEST(UsersHandlerTest, ReturnsAnEmptyArrayForNoUsers) {
  auto repository = std::make_unique<tests::mocks::MockUsersRepository>();
  EXPECT_CALL(*repository, list())
    .WillOnce(testing::Return(std::vector<User>{}));
  const UsersHandler handler{
    core::services::UsersService{std::move(repository)}};
  tests::mocks::MockRequest request;
  tests::mocks::MockResponse response;
  handler.handle(&response, &request);
  EXPECT_EQ(response.status, "200 OK");
  EXPECT_EQ(response.body, "[]");
}

} // namespace adbidable::apps::management
