#include "ortb/structs/Source.hpp"
#include "support/ortb/fixtures.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbObjectTest, RoundTripsSource) {
  expect_round_trip<structs::Source>(fixtures::Source);
}

} // namespace adbidable::ortb::tests
