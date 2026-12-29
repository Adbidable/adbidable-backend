#include "ortb/structs/Pmp.hpp"
#include "support/ortb/fixtures.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbObjectTest, RoundTripsPmp) {
  expect_round_trip<structs::Pmp>(fixtures::Pmp);
}

} // namespace adbidable::ortb::tests
