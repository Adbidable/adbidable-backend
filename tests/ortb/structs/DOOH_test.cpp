#include "ortb/structs/DOOH.hpp"
#include "support/ortb/fixtures.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbObjectTest, RoundTripsDOOH) {
  expect_round_trip<structs::DOOH>(fixtures::DOOH);
}

} // namespace adbidable::ortb::tests
