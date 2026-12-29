#include <gtest/gtest.h>

#include "core/http/http_handler.hpp"
#include "mocks/http/MockResponse.hpp"

namespace adbidable::core::http {

TEST(HttpHandlerTest, InvokesTheHandlerWithTheSuppliedResponse) {
  tests::mocks::MockResponse response;
  Callback handler = [](Response* current, Request*) { current->end("ok"); };
  handler(&response, nullptr);
  EXPECT_EQ(response.responses, 1);
  EXPECT_EQ(response.body, "ok");
}

} // namespace adbidable::core::http
