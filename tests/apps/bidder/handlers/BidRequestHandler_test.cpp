#include <string>
#include <string_view>

#include <gmock/gmock.h>

#include "apps/bidder/handlers/BidRequestHandler.hpp"
#include "core/helpers/json.hpp"
#include "mocks/http/MockRequest.hpp"
#include "mocks/http/MockResponse.hpp"

namespace adbidable::apps::bidder {

namespace json = adbidable::core::helpers::json;

class BidRequestHandlerTest : public testing::Test {
protected:
  void SetUp() override {
    EXPECT_CALL(request, getParameter("hash"))
      .WillOnce(testing::Return(std::string_view(hash)));
    handler.handle(&response, &request);
    ASSERT_TRUE(response.data);
    ASSERT_TRUE(response.aborted);
  }

  BidRequestHandler handler{core::services::BidRequestService{}};
  std::string hash = "original";
  tests::mocks::MockRequest request;
  tests::mocks::MockResponse response;
};

TEST_F(BidRequestHandlerTest, CopiesRouteHashAndWaitsForFinalChunk) {
  hash[0] = 'X';
  response.data(&response, R"({"id":"a",)", false);
  EXPECT_EQ(response.responses, 0);
  response.data(&response, R"("imp":[{"id":"s"}]})", true);
  ASSERT_EQ(response.responses, 1);
  EXPECT_EQ(response.status, "200 OK");
  EXPECT_EQ(response.headers.at("Content-Type"), "application/json");
  EXPECT_EQ(response.headers.at("Cache-Control"), "no-store");
  EXPECT_EQ(
    json::parse(response.body).value(),
    json::parse(R"({"hash":"original","body":{"id":"a","imp":[{"id":"s"}]}})")
      .value());
}

TEST_F(BidRequestHandlerTest, SendsThroughTheResponseForTheCurrentChunk) {
  tests::mocks::MockResponse current;
  response.data(&current, R"({"id":"a","imp":[{"id":"s"}]})", true);
  EXPECT_EQ(response.responses, 0);
  EXPECT_EQ(current.responses, 1);
  EXPECT_EQ(current.status, "200 OK");
}

TEST_F(BidRequestHandlerTest, ReportsInvalidNestedField) {
  response.data(&response, R"({"id":"a","imp":[{}]})", true);
  EXPECT_EQ(response.status, "400 Bad Request");
  const auto error = json::parse(response.body).value();
  EXPECT_EQ(error.at("path"), "$.imp[0].id");
  EXPECT_FALSE(error.at("message").as_string().empty());
  EXPECT_FALSE(response.close);
}

TEST_F(BidRequestHandlerTest, RejectsOversizeBeforeTheFinalChunk) {
  response.data(&response, std::string(1024 * 1024, ' '), false);
  EXPECT_EQ(response.responses, 0);
  response.data(&response, " ", false);
  EXPECT_EQ(response.responses, 1);
  EXPECT_EQ(response.status, "413 Payload Too Large");
  EXPECT_TRUE(response.close);
}

TEST_F(BidRequestHandlerTest, DoesNotWriteOnAbort) {
  response.data(&response, "{", false);
  response.aborted();
  EXPECT_EQ(response.responses, 0);
}

} // namespace adbidable::apps::bidder
