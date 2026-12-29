#include <gmock/gmock.h>

#include "apps/bidder/handlers/BidRequestHandler.hpp"
#include "apps/bidder/handlers/HealthHandler.hpp"
#include "apps/bidder/routing.hpp"
#include "mocks/http/MockRouter.hpp"

namespace adbidable::apps::bidder {

TEST(BidderRoutingTest, RegistersOnlyExpectedMethodsPathsAndHandlers) {
  using tests::mocks::calls;
  testing::StrictMock<tests::mocks::MockRouter> router;
  EXPECT_CALL(router, get("/health", calls<HealthHandler>()));
  EXPECT_CALL(router,
              post("/ortb/bid/:hash/request", calls<BidRequestHandler>()));
  EXPECT_CALL(router, post("/ortb/bid/:hash", calls<BidRequestHandler>()));
  EXPECT_CALL(router, post("/ortb/auction/:hash", calls<BidRequestHandler>()));
  EXPECT_CALL(router, post("/ortb2/bid/:hash", calls<BidRequestHandler>()));
  EXPECT_CALL(router, post("/ortb2/auction/:hash", calls<BidRequestHandler>()));
  register_routes(router);
}

} // namespace adbidable::apps::bidder
