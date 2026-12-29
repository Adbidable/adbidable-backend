#include <gtest/gtest.h>

#include "apps/bidder/handlers/BidHandler.hpp"
#include "mocks/http/MockResponse.hpp"

namespace adbidable::apps::bidder {

TEST(BidHandlerTest, EndsOnceWithoutContent) {
  tests::mocks::MockResponse response;
  BidHandler::respond(&response);
  EXPECT_EQ(response.responses, 1);
  EXPECT_EQ(response.status, "204 No Content");
  EXPECT_TRUE(response.body.empty());
}

} // namespace adbidable::apps::bidder
