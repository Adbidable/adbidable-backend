#include <memory>
#include <utility>
#include <vector>

#include <gmock/gmock.h>

#include "core/services/UsersService.hpp"
#include "mocks/repositories/MockUsersRepository.hpp"

namespace adbidable::core::services {

TEST(UsersServiceTest, ListsUsersFromTheInjectedRepositoryOnEachCall) {
  using structs::User;
  const std::vector<User> users{User::create(7, "test@example.com", "A", "B")};
  auto repository = std::make_unique<tests::mocks::MockUsersRepository>();
  EXPECT_CALL(*repository, list())
    .WillOnce(testing::Return(users))
    .WillOnce(testing::Return(std::vector<User>{}));
  const UsersService service(std::move(repository));
  EXPECT_EQ(service.list(), users);
  EXPECT_TRUE(service.list().empty());
}

} // namespace adbidable::core::services
