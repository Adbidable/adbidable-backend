#include <sstream>
#include <string_view>

#include <gtest/gtest.h>

#include "core/helpers/role.hpp"
#include "core/structs/User.hpp"

namespace adbidable::core::structs {

TEST(UserTest, AdminCanManageUsersButNotAdmins) {
  const User admin{.role = UserRole::Admin};

  EXPECT_TRUE(admin.is_enabled());
  EXPECT_TRUE(admin.can_manage_users());
  EXPECT_FALSE(admin.can_manage_admins());
  EXPECT_EQ(admin.role_label(), "admin");
}

TEST(UserTest, InactiveUsersHaveNoManagementPermissions) {
  for (const auto role : {UserRole::Admin, UserRole::Root}) {
    SCOPED_TRACE(helpers::role::to_label(role));
    const User user{.role = role, .active = false};

    EXPECT_FALSE(user.is_enabled());
    EXPECT_FALSE(user.can_manage_users());
    EXPECT_FALSE(user.can_manage_admins());
  }
}

TEST(UserTest, DeletedUsersHaveNoManagementPermissions) {
  for (const auto role : {UserRole::Admin, UserRole::Root}) {
    SCOPED_TRACE(helpers::role::to_label(role));
    const User user{.role = role, .deleted = true};

    EXPECT_FALSE(user.is_enabled());
    EXPECT_FALSE(user.can_manage_users());
    EXPECT_FALSE(user.can_manage_admins());
  }
}

TEST(UserTest, ActiveRootHasRootPermissions) {
  const User root{.role = UserRole::Root};

  EXPECT_TRUE(root.is_enabled());
  EXPECT_TRUE(root.is_root());
  EXPECT_TRUE(root.can_manage_users());
  EXPECT_TRUE(root.can_manage_admins());
  EXPECT_EQ(root.role_label(), "root");
}

TEST(UserTest, CreateInitializesFieldsAndDefaults) {
  const auto user = User::create(3, "casey@example.com", "Casey", "User");

  EXPECT_EQ(user.id, 3);
  EXPECT_EQ(user.email, "casey@example.com");
  EXPECT_EQ(user.first_name, "Casey");
  EXPECT_EQ(user.last_name, "User");
  EXPECT_EQ(user.role, UserRole::None);
  EXPECT_FALSE(user.is_root());
  EXPECT_FALSE(user.can_manage_users());
  EXPECT_FALSE(user.can_manage_admins());
  EXPECT_TRUE(user.active);
  EXPECT_FALSE(user.deleted);
  EXPECT_TRUE(user.is_enabled());
  EXPECT_NE(user.created_at, std::chrono::system_clock::time_point{});
  EXPECT_EQ(user.created_at, user.updated_at);
}

TEST(UserTest, DefaultRoleHasNoPermissions) {
  const User user{};

  EXPECT_EQ(user.role, UserRole::None);
  EXPECT_TRUE(user.active);
  EXPECT_FALSE(user.deleted);
  EXPECT_EQ(user.role_label(), "none");
  EXPECT_FALSE(user.is_root());
  EXPECT_FALSE(user.can_manage_users());
  EXPECT_FALSE(user.can_manage_admins());
}

TEST(UserTest, CreateAcceptsRole) {
  const auto user =
    User::create(4, "admin@example.com", "Alex", "Admin", UserRole::Admin);

  EXPECT_EQ(user.role, UserRole::Admin);
}

TEST(UserTest, StreamOperatorWritesUserDetailsToProvidedStream) {
  const auto user =
    User::create(5, "sam@example.com", "Sam", "User", UserRole::None);
  std::ostringstream output;

  output << user;

  EXPECT_EQ(output.str(),
            "User{id: 5, name: Sam User, email: sam@example.com, role: none, "
            "active: true, deleted: false}");
}

TEST(UserTest, ParsedRolesDeterminePermissions) {
  auto user = User::create(6, "sam@example.com", "Sam", "User",
                           helpers::role::from_label("root"));
  EXPECT_TRUE(user.is_root());
  EXPECT_TRUE(user.can_manage_admins());
  EXPECT_TRUE(user.can_manage_users());

  user.role = helpers::role::from_label("admin");
  EXPECT_FALSE(user.is_root());
  EXPECT_FALSE(user.can_manage_admins());
  EXPECT_TRUE(user.can_manage_users());

  for (const std::string_view label : {"member", "guest", "invalid"}) {
    SCOPED_TRACE(label);
    user.role = helpers::role::from_label(label);
    EXPECT_EQ(user.role_label(), "none");
    EXPECT_FALSE(user.is_root());
    EXPECT_FALSE(user.can_manage_admins());
    EXPECT_FALSE(user.can_manage_users());
  }
}

} // namespace adbidable::core::structs
