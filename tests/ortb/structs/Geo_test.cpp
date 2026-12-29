#include "ortb/structs/Geo.hpp"
#include "support/ortb/fixtures.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbObjectTest, RoundTripsGeo) {
  expect_round_trip<structs::Geo>(fixtures::Geo);
}

} // namespace adbidable::ortb::tests
