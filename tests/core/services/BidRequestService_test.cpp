#include <gtest/gtest.h>

#include "core/helpers/json.hpp"
#include "core/services/BidRequestService.hpp"

namespace adbidable::core::services {

namespace json = adbidable::core::helpers::json;

TEST(BidRequestServiceTest, EchoesHashAndValidatedOpenRtbFields) {
  const BidRequestService service;
  const auto result = service.process(
    "hash", R"({"id":"req","imp":[{"id":"ad"}],"ignored":true})");
  ASSERT_TRUE(result);
  EXPECT_EQ(
    json::parse(*result).value(),
    json::parse(R"({"hash":"hash","body":{"id":"req","imp":[{"id":"ad"}]}})")
      .value());
}

TEST(BidRequestServiceTest, PreservesTheInvalidFieldPath) {
  const BidRequestService service;
  const auto result = service.process("hash", R"({"id":"req","imp":[{}]})");
  ASSERT_FALSE(result);
  EXPECT_EQ(result.error().kind,
            BidRequestService::Error::Kind::InvalidRequest);
  EXPECT_EQ(result.error().path, "$.imp[0].id");
  EXPECT_FALSE(result.error().message.empty());
}

} // namespace adbidable::core::services
