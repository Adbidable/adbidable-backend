#include "ortb/structs/Device.hpp"
#include "support/ortb/fixtures.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbObjectTest, RoundTripsDevice) {
  expect_round_trip<structs::Device>(fixtures::Device);
}

} // namespace adbidable::ortb::tests
