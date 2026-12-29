#include <gtest/gtest.h>

#include "ortb/json/errors.hpp"

namespace adbidable::ortb::json::detail {

TEST(OpenRtbErrorsTest, IdentifiesNestedFieldsAndArrayIndexes) {
  const auto path = field_path(index_path(field_path("$", "imp"), 12), "id");
  const auto failure = error_at(path, "missing");
  EXPECT_EQ(failure.error().path, "$.imp[12].id");
  EXPECT_EQ(failure.error().message, "missing");
}

} // namespace adbidable::ortb::json::detail
