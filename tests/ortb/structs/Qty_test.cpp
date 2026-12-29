#include "ortb/structs/Qty.hpp"
#include "support/ortb/fixtures.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbObjectTest, RoundTripsQty) {
  expect_round_trip<structs::Qty>(fixtures::Qty);
}

} // namespace adbidable::ortb::tests
