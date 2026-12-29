#include <string_view>

#include <gtest/gtest.h>

#include "core/helpers/role.hpp"

namespace adbidable::core::helpers::role {

using structs::UserRole;

TEST(RoleTest, ConvertsRolesToLabels) {
  EXPECT_EQ(to_label(UserRole::Root), "root");
  EXPECT_EQ(to_label(UserRole::Admin), "admin");
  EXPECT_EQ(to_label(UserRole::None), "none");
}

TEST(RoleTest, ParsesStringViewLabels) {
  EXPECT_EQ(from_label("root"), UserRole::Root);
  EXPECT_EQ(from_label("admin"), UserRole::Admin);
  EXPECT_EQ(from_label("none"), UserRole::None);

  constexpr std::string_view label = "prefix:admin:suffix";
  EXPECT_EQ(from_label(label.substr(7, 5)), UserRole::Admin);
}

TEST(RoleTest, UnknownAndRemovedLabelsResolveToNone) {
  for (const std::string_view label :
       {"", "member", "guest", "unknown", "ROOT", "admin "}) {
    SCOPED_TRACE(label);
    EXPECT_EQ(from_label(label), UserRole::None);
  }
}

} // namespace adbidable::core::helpers::role
