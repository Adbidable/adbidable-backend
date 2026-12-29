#include "ortb/structs/RefSettings.hpp"
#include "support/ortb/fixtures.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbObjectTest, RoundTripsRefSettings) {
  expect_round_trip<structs::RefSettings>(fixtures::RefSettings);
}

} // namespace adbidable::ortb::tests
