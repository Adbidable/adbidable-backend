#include <string>

#include <gtest/gtest.h>

#include "core/helpers/json.hpp"
#include "support/HttpClient.hpp"
#include "support/ServerProcess.hpp"

namespace adbidable::tests {

namespace json = adbidable::core::helpers::json;

TEST(BidderDependenciesTest, ProcessesChunkedDataAfterARejectedRequest) {
  const auto port = available_port();
  ServerProcess server(APP_EXECUTABLE, std::to_string(port));
  const HttpClient client(port);
  ASSERT_NO_FATAL_FAILURE(client.check_health(server));

  const auto rejected = client.post("/ortb/bid/invalid/request", "{}");
  ASSERT_EQ(rejected.result_int(), 400);

  const auto response = client.post(
    "/ortb/bid/abc/request", R"({"id":"one","imp":[{"id":"slot"}]})", true);
  ASSERT_EQ(response.result_int(), 200);
  const auto result = json::parse(response.body()).value();
  EXPECT_EQ(result.at("hash"), "abc");
  EXPECT_EQ(result.at("body").at("id"), "one");
}

} // namespace adbidable::tests
