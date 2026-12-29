#include "ortb/structs/Format.hpp"
#include "support/ortb/fixtures.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbObjectTest, RoundTripsFormat) {
  expect_round_trip<structs::Format>(fixtures::Format);
}

} // namespace adbidable::ortb::tests
