#include "ortb/structs/Content.hpp"
#include "support/ortb/fixtures.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbObjectTest, RoundTripsContent) {
  expect_round_trip<structs::Content>(fixtures::Content);
}

} // namespace adbidable::ortb::tests
