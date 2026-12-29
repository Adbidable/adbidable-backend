#include "ortb/structs/Producer.hpp"
#include "support/ortb/fixtures.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbObjectTest, RoundTripsProducer) {
  expect_round_trip<structs::Producer>(fixtures::Producer);
}

} // namespace adbidable::ortb::tests
