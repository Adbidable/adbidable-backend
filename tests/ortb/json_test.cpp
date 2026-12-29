#include <expected>
#include <optional>
#include <string>
#include <string_view>

#include "core/helpers/json.hpp"
#include "ortb/structs.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbJsonTest, DistinguishesAbsentDomainFromInvalidRequest) {
  const auto domain =
    [](std::string_view input) -> json::Result<std::optional<std::string>> {
    return json::parse<structs::BidRequest>(input).transform(
      [](const auto& request) {
        return request.site.and_then(
          [](const auto& site) { return site.domain; });
      });
  };

  const auto present =
    domain(R"({"id":"a","imp":[{"id":"s"}],"site":{"domain":"example.com"}})");
  ASSERT_TRUE(present);
  EXPECT_EQ(*present, "example.com");

  const auto absent = domain(R"({"id":"a","imp":[{"id":"s"}]})");
  ASSERT_TRUE(absent);
  EXPECT_FALSE(absent->has_value());

  const auto invalid =
    domain(R"({"id":"a","imp":[{"id":"s"}],"site":{"domain":42}})");
  ASSERT_FALSE(invalid);
  EXPECT_EQ(invalid.error().path, "$.site.domain");
}

TEST(OpenRtbJsonTest, SupportsNoBidResponse) {
  expect_round_trip<structs::BidResponse>(R"({"id":"auction","nbr":1})");
}

TEST(OpenRtbJsonTest, RejectsInvalidJsonDocuments) {
  expect_parse_error<structs::BidRequest>("", "$");
  expect_parse_error<structs::BidRequest>(R"({"id":)", "$");
  expect_parse_error<structs::BidRequest>(R"({"id":"a"} {})", "$");
  expect_parse_error<structs::BidRequest>(R"({"id":"a",})", "$");
  expect_parse_error<structs::Imp>(R"({"id":"slot","bidfloor":1e400})", "$");
  expect_parse_error<structs::Imp>(R"({"id":"slot","ext":{"prices":[-1e400]}})",
                                   "$");
  expect_parse_error<structs::Imp>(R"({"id":"slot","future":1e400})", "$");
}

TEST(OpenRtbJsonTest, UsesLastDuplicateValueBeforeValidation) {
  const auto imp = json::parse<structs::Imp>(
    R"({"id":42,"\u0069d":"slot","ext":{"name":1,"name":2}})");
  ASSERT_TRUE(imp);
  EXPECT_EQ(imp->id, "slot");
  ASSERT_TRUE(imp->ext);
  EXPECT_EQ(*imp->ext, core::helpers::json::parse(R"({"name":2})").value());
  expect_parse_error<structs::Imp>(R"({"id":"slot","id":42})", "$.id");
}

TEST(OpenRtbJsonTest, AcceptsWhitespaceAndEscapedStrings) {
  expect_round_trip<structs::Imp>(
    R"( {"id":"slot\u002d1","ext":{"name":"a\nb","empty":"","":"value"}} )");
}

TEST(OpenRtbJsonTest, SerializesGenericJsonDocument) {
  const auto request = json::parse<structs::BidRequest>(
    R"({"id":"auction-1","imp":[{"id":"slot-1"}]})");
  ASSERT_TRUE(request.has_value());
  const std::expected<json::Value, json::Error> body = json::to_json(*request);
  ASSERT_TRUE(body.has_value());
  const json::Value document = {
    {"hash", "test-\"hash\""},
    {"body", *body},
  };

  const auto serialized = json::serialize_document(document);
  EXPECT_EQ(
    core::helpers::json::parse(serialized).value(),
    core::helpers::json::parse(
      R"({"hash":"test-\"hash\"","body":{"id":"auction-1","imp":[{"id":"slot-1"}]}})")
      .value());
  const auto decoded = json::from_json<structs::BidRequest>(*body);
  ASSERT_TRUE(decoded.has_value());
  EXPECT_EQ(*decoded, *request);
  EXPECT_EQ(json::serialize_document(nullptr), "null");
}

} // namespace adbidable::ortb::tests
