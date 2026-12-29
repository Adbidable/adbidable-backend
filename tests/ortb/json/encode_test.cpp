#include <limits>

#include "core/helpers/json.hpp"
#include "ortb/structs.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbJsonTest, PreservesAbsentAndExplicitOptionalValues) {
  auto request = json::parse<structs::BidRequest>(
    R"({"id":"auction","imp":[{"id":"slot"}],"test":0,"bcat":[]})");
  ASSERT_TRUE(request.has_value());
  EXPECT_EQ(request->test, 0);
  EXPECT_FALSE(request->at.has_value());
  ASSERT_TRUE(request->bcat.has_value());
  EXPECT_TRUE(request->bcat->empty());

  auto encoded = json::to_json(*request);
  ASSERT_TRUE(encoded.has_value());
  EXPECT_FALSE(encoded->as_object().contains("at"));
  EXPECT_EQ(encoded->as_object().at("test").as_int64(), 0);
  EXPECT_TRUE(encoded->as_object().at("bcat").is_array());
}

TEST(OpenRtbJsonTest, RejectsInvalidObjectsDuringSerialization) {
  const structs::BidRequest request{.id = "auction"};
  const auto encoded = json::to_json(request);
  ASSERT_FALSE(encoded.has_value());
  EXPECT_EQ(encoded.error().path, "$.imp");

  const structs::Bid bid{.id = "bid",
                         .impid = "slot",
                         .price = std::numeric_limits<double>::infinity()};
  const auto response = json::serialize(bid);
  ASSERT_FALSE(response.has_value());
  EXPECT_EQ(response.error().path, "$.price");

  const structs::Imp imp{
    .id = "slot",
    .ext = core::helpers::json::Value(core::helpers::json::Array{})};
  const auto extension = json::to_json(imp);
  ASSERT_FALSE(extension.has_value());
  EXPECT_EQ(extension.error().path, "$.ext");
}

} // namespace adbidable::ortb::tests
