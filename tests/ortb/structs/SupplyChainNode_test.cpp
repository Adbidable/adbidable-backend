#include "ortb/structs/SupplyChainNode.hpp"
#include "support/ortb/fixtures.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbObjectTest, RoundTripsSupplyChainNode) {
  expect_round_trip<structs::SupplyChainNode>(fixtures::SupplyChainNode);
}

} // namespace adbidable::ortb::tests
