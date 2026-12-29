#include "ortb/structs/SupplyChain.hpp"
#include "support/ortb/fixtures.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbObjectTest, RoundTripsSupplyChain) {
  expect_round_trip<structs::SupplyChain>(fixtures::SupplyChain);
}

} // namespace adbidable::ortb::tests
