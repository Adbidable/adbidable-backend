#include "ortb/structs/UID.hpp"
#include "support/ortb/fixtures.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbObjectTest, RoundTripsUID) {
  expect_round_trip<structs::UID>(fixtures::UID);
}

} // namespace adbidable::ortb::tests
