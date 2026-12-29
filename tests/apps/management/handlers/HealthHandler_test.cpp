#include <gtest/gtest.h>

#include "apps/management/handlers/HealthHandler.hpp"
#include "mocks/http/MockRequest.hpp"
#include "mocks/http/MockResponse.hpp"

namespace adbidable::apps::management {

TEST(ManagementHealthHandlerTest, ReturnsJsonStatus) {
  tests::mocks::MockRequest request;
  tests::mocks::MockResponse response;
  HealthHandler{}.handle(&response, &request);
  EXPECT_EQ(response.responses, 1);
  EXPECT_EQ(response.status, "200 OK");
  EXPECT_EQ(response.headers.at("Content-Type"), "application/json");
  EXPECT_EQ(response.body, R"({"status":"ok"})");
}

} // namespace adbidable::apps::management
