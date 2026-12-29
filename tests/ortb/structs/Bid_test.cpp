#include "ortb/structs/Bid.hpp"
#include "support/ortb/fixtures.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbObjectTest, RoundTripsBid) {
  expect_round_trip<structs::Bid>(fixtures::Bid);
}

} // namespace adbidable::ortb::tests
