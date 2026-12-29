#include <gtest/gtest.h>

#include "core/repositories/DummyUsersRepository.hpp"

namespace adbidable::core::repositories {

TEST(DummyUsersRepositoryTest, ReturnsDistinctSyntheticUsers) {
  const auto users = DummyUsersRepository{}.list();
  ASSERT_EQ(users.size(), 2);
  EXPECT_EQ(users[0].id, 1);
  EXPECT_EQ(users[0].email, "alex@example.com");
  EXPECT_EQ(users[0].role_label(), "admin");
  EXPECT_EQ(users[1].id, 2);
  EXPECT_EQ(users[1].email, "sam@example.com");
  EXPECT_EQ(users[1].role_label(), "none");
}

} // namespace adbidable::core::repositories
