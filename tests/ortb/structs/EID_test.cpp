#include "ortb/structs/EID.hpp"
#include "support/ortb/fixtures.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbObjectTest, RoundTripsEID) {
  expect_round_trip<structs::EID>(fixtures::EID);
}

} // namespace adbidable::ortb::tests
