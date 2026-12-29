#include "ortb/structs/Publisher.hpp"
#include "support/ortb/fixtures.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbObjectTest, RoundTripsPublisher) {
  expect_round_trip<structs::Publisher>(fixtures::Publisher);
}

} // namespace adbidable::ortb::tests
