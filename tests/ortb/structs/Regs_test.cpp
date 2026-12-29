#include "ortb/structs/Regs.hpp"
#include "support/ortb/fixtures.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbObjectTest, RoundTripsRegs) {
  expect_round_trip<structs::Regs>(fixtures::Regs);
}

} // namespace adbidable::ortb::tests
