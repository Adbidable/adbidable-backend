#include "ortb/structs/Audio.hpp"
#include "support/ortb/fixtures.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbObjectTest, RoundTripsAudio) {
  expect_round_trip<structs::Audio>(fixtures::Audio);
}

} // namespace adbidable::ortb::tests
