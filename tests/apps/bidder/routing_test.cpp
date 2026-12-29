#include <gmock/gmock.h>

#include "apps/bidder/routing.hpp"
#include "mocks/http/MockRouter.hpp"

namespace adbidable::apps::bidder {

TEST(BidderRoutingTest, RegistersOnlyExpectedMethodsPathsAndHandlers) {
  using tests::mocks::calls;
  testing::StrictMock<tests::mocks::MockRouter> router;
  BidRequestHandler bid_request{core::services::BidRequestService{}};
  EXPECT_CALL(router, get("/health", calls(HealthHandler::handle)));
  EXPECT_CALL(router, post("/ortb/bid/:hash/request", testing::_));
  EXPECT_CALL(router, post("/ortb/bid/:hash", calls(BidHandler::handle)));
  EXPECT_CALL(router, post("/ortb/auction/:hash", calls(BidHandler::handle)));
  EXPECT_CALL(router, post("/ortb2/bid/:hash", calls(BidHandler::handle)));
  EXPECT_CALL(router, post("/ortb2/auction/:hash", calls(BidHandler::handle)));
  register_routes(router, bid_request);
}

} // namespace adbidable::apps::bidder
