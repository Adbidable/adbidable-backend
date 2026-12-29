#include <chrono>
#include <cstdint>
#include <string>
#include <string_view>
#include <utility>

#include <gtest/gtest.h>

#include "core/helpers/json.hpp"
#include "support/HttpClient.hpp"
#include "support/ServerProcess.hpp"

namespace adbidable::tests {

namespace json = adbidable::core::helpers::json;

using boost::beast::http::status;

TEST(BidderMainTest, DefaultPortHealthcheck) {
  const auto port = available_port(8080);
  ServerProcess server(APP_EXECUTABLE);
  HttpClient(port).check_health(server);
}

TEST(BidderMainTest, UsesOnlyItsOwnPortVariable) {
  const auto port = available_port();
  ServerProcess server(APP_EXECUTABLE, std::to_string(port), "invalid");
  HttpClient(port).check_health(server);
}

TEST(BidderMainTest, RejectsInvalidPort) {
  ServerProcess server(APP_EXECUTABLE, "65536");
  ASSERT_TRUE(server.wait_for_exit(std::chrono::seconds(5)));
  EXPECT_GT(server.exit_code(), 0);
  EXPECT_NE(server.errors().find("BIDDER_PORT"), std::string::npos);
}

class BidderHttpTest : public testing::TestWithParam<std::string_view> {
protected:
  const std::uint16_t port = available_port();
  ServerProcess server{APP_EXECUTABLE, std::to_string(port)};
  HttpClient client{port};

  void SetUp() override {
    client.check_health(server);
  }
  void TearDown() override {
    client.check_health(server);
  }

  json::Value post(std::string body, status expected = status::ok,
                   std::string_view hash = "test-hash", bool chunked = false) {
    constexpr std::string_view parameter = ":hash";
    std::string path{GetParam()};
    path.replace(path.find(parameter), parameter.size(), hash);
    const auto response = client.post(path, std::move(body), chunked);
    EXPECT_EQ(response.result(), expected);
    EXPECT_EQ(response.reason(), boost::beast::http::obsolete_reason(expected));
    EXPECT_EQ(response["Content-Type"], "application/json");
    EXPECT_EQ(response["Cache-Control"], "no-store");
    return json::parse(response.body()).value();
  }
};

TEST_P(BidderHttpTest, ValidatesRegularAndChunkedRequestsAndEchoesRouteHash) {
  const auto payload = R"({
    "id":"auction-1","imp":[{"id":"slot-1","banner":{"w":300,"h":250}}],
    "site":{"domain":"example.com"},"test":0,"ext":{"custom":{"enabled":true}},
    "unknown":"ignored"
  })";
  auto body = json::parse(payload).value();
  body.as_object().erase("unknown");
  json::Value expected = {
    {"hash", "test-hash"},
    {"body", body},
  };
  EXPECT_EQ(post(payload), expected);
  EXPECT_EQ(post(payload, status::ok, "test-hash", true), expected);
  expected.at("hash") = "other-hash";
  EXPECT_EQ(post(payload, status::ok, "other-hash"), expected);
}

TEST_P(BidderHttpTest, UsesLastDuplicateKeyInNestedObjects) {
  EXPECT_EQ(
    post(
      R"({"id":"old","id":"new","imp":[{"id":"slot","ext":{"x":1,"x":2}}]})"),
    json::parse(
      R"({"hash":"test-hash","body":{"id":"new","imp":[{"id":"slot","ext":{"x":2}}]}})")
      .value());
}

TEST_P(BidderHttpTest, ReturnsFieldPathAndMessageForInvalidRequests) {
  struct InvalidRequest {
    const char* body;
    const char* path;
  };
  const InvalidRequest cases[] = {
    {"", "$"},
    {"{", "$"},
    {"{}", "$.id"},
    {R"({"id":"auction","imp":[{}]})", "$.imp[0].id"},
    {R"({"id":"auction","imp":[{"id":"slot","id":42}]})", "$.imp[0].id"},
    {R"({"id":"auction","imp":[{"id":"slot"}],"ext":{"x":1e400}})", "$"},
    {R"({"id":42,"imp":[{"id":"slot"}]})", "$.id"},
  };
  for (const auto& [body, path] : cases) {
    SCOPED_TRACE(body);
    const auto error = post(body, status::bad_request);
    EXPECT_EQ(error.at("path"), path);
    EXPECT_FALSE(error.at("message").as_string().empty());
  }
}

TEST_P(BidderHttpTest, AcceptsExactlyOneMiBAndRejectsOneExtraByte) {
  std::string payload = R"({"id":"auction","imp":[{"id":"slot"}]})";
  const json::Value expected = {
    {"hash", "test-hash"},
    {"body", json::parse(payload).value()},
  };
  payload.resize(1024 * 1024, ' ');
  EXPECT_EQ(post(payload), expected);
  const auto error = post(payload + " ", status::payload_too_large);
  EXPECT_FALSE(error.at("message").as_string().empty());
}

INSTANTIATE_TEST_SUITE_P(BidRoutes, BidderHttpTest,
                         testing::Values("/ortb/bid/:hash/request",
                                         "/ortb/bid/:hash",
                                         "/ortb/auction/:hash",
                                         "/ortb2/bid/:hash",
                                         "/ortb2/auction/:hash"));

} // namespace adbidable::tests
