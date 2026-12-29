#include "ortb/structs/Network.hpp"
#include "support/ortb/fixtures.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbObjectTest, RoundTripsNetwork) {
  expect_round_trip<structs::Network>(fixtures::Network);
}

} // namespace adbidable::ortb::tests
