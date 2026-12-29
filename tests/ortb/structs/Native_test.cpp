#include "ortb/structs/Native.hpp"
#include "support/ortb/fixtures.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbObjectTest, RoundTripsNative) {
  expect_round_trip<structs::Native>(fixtures::Native);
}

} // namespace adbidable::ortb::tests
