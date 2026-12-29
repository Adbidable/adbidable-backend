#include "ortb/structs/Deal.hpp"
#include "support/ortb/fixtures.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbObjectTest, RoundTripsDeal) {
  expect_round_trip<structs::Deal>(fixtures::Deal);
}

} // namespace adbidable::ortb::tests
