#include "ortb/structs.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbJsonTest, AcceptsOtherInventoryContexts) {
  expect_round_trip<structs::BidRequest>(
    R"({"id":"app-auction","imp":[{"id":"slot"}],"app":{"bundle":"com.example.app"}})");
  expect_round_trip<structs::BidRequest>(
    R"({"id":"dooh-auction","imp":[{"id":"slot","qty":{"multiplier":14.2}}],"dooh":{"venuetype":["501"]}})");
}

TEST(OpenRtbJsonTest, RejectsMissingOrEmptyRequiredFields) {
  expect_parse_error<structs::BidRequest>(R"({"imp":[{"id":"slot"}]})", "$.id");
  expect_parse_error<structs::BidRequest>(R"({"id":"auction"})", "$.imp");
  expect_parse_error<structs::BidRequest>(R"({"id":"auction","imp":[]})",
                                          "$.imp");
  expect_parse_error<structs::BidRequest>(R"({"id":"","imp":[{"id":"slot"}]})",
                                          "$.id");
  expect_parse_error<structs::BidRequest>(R"({"id":"auction","imp":[{}]})",
                                          "$.imp[0].id");
  expect_parse_error<structs::Video>(R"({"w":640})", "$.mimes");
  expect_parse_error<structs::SeatBid>(R"({"bid":[]})", "$.bid");
  expect_parse_error<structs::Bid>(R"({"id":"bid","impid":"slot"})", "$.price");
}

TEST(OpenRtbJsonTest, ValidatesConditionalRequirements) {
  expect_parse_error<structs::BidRequest>(
    R"({"id":"auction","imp":[{"id":"slot"}],"site":{},"app":{}})", "$");
  expect_parse_error<structs::Qty>(R"({"multiplier":2.5,"sourcetype":1})",
                                   "$.vendor");
  expect_round_trip<structs::Qty>(
    R"({"multiplier":2.5,"sourcetype":1,"vendor":"vendor.example"})");
}

} // namespace adbidable::ortb::tests
