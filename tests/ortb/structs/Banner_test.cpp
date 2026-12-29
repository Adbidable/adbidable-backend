#include "ortb/structs/Banner.hpp"
#include "support/ortb/fixtures.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbObjectTest, RoundTripsBanner) {
  expect_round_trip<structs::Banner>(fixtures::Banner);
}

} // namespace adbidable::ortb::tests
