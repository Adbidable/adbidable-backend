#include "ortb/structs/DurFloors.hpp"
#include "support/ortb/fixtures.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbObjectTest, RoundTripsDurFloors) {
  expect_round_trip<structs::DurFloors>(fixtures::DurFloors);
}

} // namespace adbidable::ortb::tests
