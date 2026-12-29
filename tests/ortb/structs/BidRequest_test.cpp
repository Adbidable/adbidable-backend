#include "ortb/structs/BidRequest.hpp"
#include "support/ortb/fixtures.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbObjectTest, RoundTripsBidRequest) {
  expect_round_trip<structs::BidRequest>(fixtures::BidRequest);
}

} // namespace adbidable::ortb::tests
