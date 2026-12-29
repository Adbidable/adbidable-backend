#include <vector>

#include <gmock/gmock.h>

#include "core/repositories/UsersRepository.hpp"
#include "mocks/repositories/MockUsersRepository.hpp"

namespace adbidable::core::repositories {

TEST(UsersRepositoryTest, SupportsAnEmptyListing) {
  tests::mocks::MockUsersRepository mock;
  EXPECT_CALL(mock, list())
    .WillOnce(testing::Return(std::vector<structs::User>{}));
  const UsersRepository& repository = mock;
  EXPECT_TRUE(repository.list().empty());
}

} // namespace adbidable::core::repositories
