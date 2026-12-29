#include "core/helpers/json.hpp"
#include "ortb/structs.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbJsonTest, PreservesExtensionsAndIgnoresUnknownFields) {
  const auto result = json::parse<structs::BidRequest>(
    R"({"id":"auction","imp":[{"id":"slot","ext":{"nested":{"value":true}}}],"future_field":42})");
  ASSERT_TRUE(result.has_value());
  ASSERT_TRUE(result->imp.front().ext.has_value());
  EXPECT_TRUE(result->imp.front().ext->at_pointer("/nested/value").as_bool());
  const auto encoded = json::to_json(*result);
  ASSERT_TRUE(encoded.has_value());
  EXPECT_FALSE(encoded->as_object().contains("future_field"));
  EXPECT_TRUE(encoded->at_pointer("/imp/0/ext/nested/value").as_bool());
}

TEST(OpenRtbJsonTest, DropsUnknownNestedBidRequestFields) {
  const auto request = json::parse<structs::BidRequest>(
    R"({"id":"auction","imp":[{"id":"slot","banner":{"w":300,"future":42},"future":true}],"ext":{"future":42}})");
  ASSERT_TRUE(request.has_value());
  const auto encoded = json::to_json(*request);
  ASSERT_TRUE(encoded.has_value());
  EXPECT_EQ(
    *encoded,
    core::helpers::json::parse(
      R"({"id":"auction","imp":[{"id":"slot","banner":{"w":300}}],"ext":{"future":42}})")
      .value());
}

TEST(OpenRtbJsonTest, RejectsInvalidFieldTypes) {
  expect_parse_error<structs::BidRequest>(R"({"id":42,"imp":[{"id":"slot"}]})",
                                          "$.id");
  expect_parse_error<structs::BidRequest>(R"({"id":"auction","imp":{}})",
                                          "$.imp");
  expect_parse_error<structs::BidRequest>(
    R"({"id":"auction","imp":[{"id":"slot","video":{"mimes":[7]}}]})",
    "$.imp[0].video.mimes[0]");
  expect_parse_error<structs::Imp>(R"({"id":"slot","secure":true})",
                                   "$.secure");
  expect_parse_error<structs::Imp>(R"({"id":"slot","secure":1.0})", "$.secure");
  expect_parse_error<structs::Imp>(
    R"({"id":"slot","secure":9223372036854775808})", "$.secure");
  expect_parse_error<structs::Imp>(R"({"id":"slot","ext":[]})", "$.ext");
  expect_parse_error<structs::Imp>(R"({"id":"slot","banner":null})",
                                   "$.banner");
  expect_parse_error<structs::Bid>(
    R"({"id":"bid","impid":"slot","price":"1.20"})", "$.price");
}

} // namespace adbidable::ortb::tests
