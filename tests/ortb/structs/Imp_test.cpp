#include "ortb/structs/Imp.hpp"
#include "support/ortb/fixtures.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbObjectTest, RoundTripsImp) {
  expect_round_trip<structs::Imp>(fixtures::Imp);
}

} // namespace adbidable::ortb::tests
