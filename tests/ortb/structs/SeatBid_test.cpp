#include "ortb/structs/SeatBid.hpp"
#include "support/ortb/fixtures.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbObjectTest, RoundTripsSeatBid) {
  expect_round_trip<structs::SeatBid>(fixtures::SeatBid);
}

} // namespace adbidable::ortb::tests
