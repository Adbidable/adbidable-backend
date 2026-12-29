#include "ortb/structs/Data.hpp"
#include "support/ortb/fixtures.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbObjectTest, RoundTripsData) {
  expect_round_trip<structs::Data>(fixtures::Data);
}

} // namespace adbidable::ortb::tests
