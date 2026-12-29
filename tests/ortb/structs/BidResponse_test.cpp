#include "ortb/structs/BidResponse.hpp"
#include "support/ortb/fixtures.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbObjectTest, RoundTripsBidResponse) {
  expect_round_trip<structs::BidResponse>(fixtures::BidResponse);
}

} // namespace adbidable::ortb::tests
