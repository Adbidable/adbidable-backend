#include "ortb/structs/User.hpp"
#include "support/ortb/fixtures.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbObjectTest, RoundTripsUser) {
  expect_round_trip<structs::User>(fixtures::User);
}

} // namespace adbidable::ortb::tests
