#include <chrono>
#include <string>

#include <gtest/gtest.h>

#include "support/HttpClient.hpp"
#include "support/ServerProcess.hpp"

namespace adbidable::tests {

TEST(ManagementMainTest, DefaultPortHealthcheck) {
  const auto port = available_port(8080);
  ServerProcess server(APP_EXECUTABLE);
  HttpClient(port).check_health(server);
}

TEST(ManagementMainTest, UsesOnlyItsOwnPortVariable) {
  const auto port = available_port();
  ServerProcess server(APP_EXECUTABLE, "invalid", std::to_string(port));
  HttpClient(port).check_health(server);
}

TEST(ManagementMainTest, RejectsInvalidPort) {
  ServerProcess server(APP_EXECUTABLE, {}, "65536");
  ASSERT_TRUE(server.wait_for_exit(std::chrono::seconds(5)));
  EXPECT_GT(server.exit_code(), 0);
  EXPECT_NE(server.errors().find("MANAGEMENT_PORT"), std::string::npos);
}

TEST(ManagementMainTest, RejectsAnOccupiedPort) {
  const auto port = available_port();
  const auto value = std::to_string(port);
  ServerProcess first(APP_EXECUTABLE, {}, value);
  const HttpClient client(port);
  ASSERT_NO_FATAL_FAILURE(client.check_health(first));

  ServerProcess second(APP_EXECUTABLE, {}, value);
  ASSERT_TRUE(second.wait_for_exit(std::chrono::seconds(5)));
  EXPECT_GT(second.exit_code(), 0);
  EXPECT_NE(second.errors().find("Failed to listen on port " + value),
            std::string::npos);
  client.check_health(first);
}

} // namespace adbidable::tests
