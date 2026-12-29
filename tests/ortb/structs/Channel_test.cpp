#include "ortb/structs/Channel.hpp"
#include "support/ortb/fixtures.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbObjectTest, RoundTripsChannel) {
  expect_round_trip<structs::Channel>(fixtures::Channel);
}

} // namespace adbidable::ortb::tests
