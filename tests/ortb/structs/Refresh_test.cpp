#include "ortb/structs/Refresh.hpp"
#include "support/ortb/fixtures.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbObjectTest, RoundTripsRefresh) {
  expect_round_trip<structs::Refresh>(fixtures::Refresh);
}

} // namespace adbidable::ortb::tests
