#include <string_view>

#include <gtest/gtest.h>

#include "ortb/json/common.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbFieldsTest, StopsAtFirstFailure) {
  structs::Imp imp;
  int visits = 0;
  auto result = json::detail::visit_fields(
    imp, [&](std::string_view name, auto&) -> json::Result<void> {
      ++visits;
      return json::detail::error_at(json::detail::field_path("$", name),
                                    "invalid");
    });
  ASSERT_FALSE(result);
  EXPECT_EQ(result.error().path, "$.id");
  EXPECT_EQ(visits, 1);
}

} // namespace adbidable::ortb::tests
