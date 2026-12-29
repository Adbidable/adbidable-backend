#include <gtest/gtest.h>

#include "core/http/status_codes.hpp"

namespace adbidable::core::http {

TEST(HttpStatusTest, PreservesBidderStatusCodesAndReasonPhrases) {
  EXPECT_EQ(status::OK, "200 OK");
  EXPECT_EQ(status::NoContent, "204 No Content");
  EXPECT_EQ(status::BadRequest, "400 Bad Request");
  EXPECT_EQ(status::PayloadTooLarge, "413 Payload Too Large");
  EXPECT_EQ(status::InternalServerError, "500 Internal Server Error");
}

TEST(HttpStatusTest, ProvidesCompleteStatusTextAcrossResponseClasses) {
  EXPECT_EQ(status::EarlyHints, "103 Early Hints");
  EXPECT_EQ(status::MultiStatus, "207 Multi-Status");
  EXPECT_EQ(status::PermanentRedirect, "308 Permanent Redirect");
  EXPECT_EQ(status::TooManyRequests, "429 Too Many Requests");
  EXPECT_EQ(status::ServiceUnavailable, "503 Service Unavailable");
}

} // namespace adbidable::core::http
