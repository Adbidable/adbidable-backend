#include "ortb/structs/Segment.hpp"
#include "support/ortb/fixtures.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbObjectTest, RoundTripsSegment) {
  expect_round_trip<structs::Segment>(fixtures::Segment);
}

} // namespace adbidable::ortb::tests
