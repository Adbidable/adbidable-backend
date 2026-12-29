#include "ortb/structs/UserAgent.hpp"
#include "support/ortb/fixtures.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbObjectTest, RoundTripsUserAgent) {
  expect_round_trip<structs::UserAgent>(fixtures::UserAgent);
}

} // namespace adbidable::ortb::tests
