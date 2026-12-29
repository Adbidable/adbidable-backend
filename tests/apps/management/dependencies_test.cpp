#include <gtest/gtest.h>

#include "apps/management/dependencies.hpp"
#include "core/helpers/json.hpp"
#include "mocks/http/MockResponse.hpp"

namespace adbidable::apps::management {

namespace json = adbidable::core::helpers::json;

TEST(ManagementDependenciesTest, HandlerOwnsTheConfiguredRepository) {
  const auto handler = make_users_handler();
  tests::mocks::MockResponse response;
  handler.respond(&response);
  const auto result = json::parse(response.body).value();
  ASSERT_TRUE(result.is_array());
  ASSERT_EQ(result.as_array().size(), 2);
  EXPECT_EQ(result.at(0).at("email"), "alex@example.com");
}

} // namespace adbidable::apps::management
