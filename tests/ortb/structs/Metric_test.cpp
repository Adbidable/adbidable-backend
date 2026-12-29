#include "ortb/structs/Metric.hpp"
#include "support/ortb/fixtures.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbObjectTest, RoundTripsMetric) {
  expect_round_trip<structs::Metric>(fixtures::Metric);
}

} // namespace adbidable::ortb::tests
