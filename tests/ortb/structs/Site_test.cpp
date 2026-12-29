#include "ortb/structs/Site.hpp"
#include "support/ortb/fixtures.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbObjectTest, RoundTripsSite) {
  expect_round_trip<structs::Site>(fixtures::Site);
}

} // namespace adbidable::ortb::tests
