#include "ortb/structs/Video.hpp"
#include "support/ortb/fixtures.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbObjectTest, RoundTripsVideo) {
  expect_round_trip<structs::Video>(fixtures::Video);
}

} // namespace adbidable::ortb::tests
