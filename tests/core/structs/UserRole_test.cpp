#include <gtest/gtest.h>

#include "core/structs/UserRole.hpp"

namespace adbidable::core::structs {

TEST(UserRoleTest, ValueInitializedRoleIsNone) {
  EXPECT_EQ(UserRole{}, UserRole::None);
}

} // namespace adbidable::core::structs
