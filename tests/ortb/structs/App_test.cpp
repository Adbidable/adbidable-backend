#include "ortb/structs/App.hpp"
#include "support/ortb/fixtures.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbObjectTest, RoundTripsApp) {
  expect_round_trip<structs::App>(fixtures::App);
}

} // namespace adbidable::ortb::tests
