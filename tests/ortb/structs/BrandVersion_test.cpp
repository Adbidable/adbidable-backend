#include "ortb/structs/BrandVersion.hpp"
#include "support/ortb/fixtures.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbObjectTest, RoundTripsBrandVersion) {
  expect_round_trip<structs::BrandVersion>(fixtures::BrandVersion);
}

} // namespace adbidable::ortb::tests
