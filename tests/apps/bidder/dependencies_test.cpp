#include <gmock/gmock.h>

#include "apps/bidder/dependencies.hpp"
#include "core/helpers/json.hpp"
#include "mocks/http/MockRequest.hpp"
#include "mocks/http/MockResponse.hpp"

namespace adbidable::apps::bidder {

namespace json = adbidable::core::helpers::json;

TEST(BidderDependenciesTest, HandlerProcessesDataAfterStartup) {
  const auto handler = make_bid_request_handler();
  tests::mocks::MockRequest request;
  tests::mocks::MockResponse response;
  EXPECT_CALL(request, getParameter("hash")).WillOnce(testing::Return("abc"));
  handler.receive(&response, &request);
  ASSERT_TRUE(response.data);
  response.data(R"({"id":"one","imp":[{"id":"slot"}]})", true);
  EXPECT_EQ(response.status, "200 OK");
  const auto result = json::parse(response.body).value();
  EXPECT_EQ(result.at("hash"), "abc");
  EXPECT_EQ(result.at("body").at("id"), "one");
}

} // namespace adbidable::apps::bidder
