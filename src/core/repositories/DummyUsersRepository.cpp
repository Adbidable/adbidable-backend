#include <vector>

#include "DummyUsersRepository.hpp"
#include "core/structs/User.hpp"
#include "core/structs/UserRole.hpp"

namespace adbidable::core::repositories {

using structs::User;
using structs::UserRole;

std::vector<User> DummyUsersRepository::list() const {
  return {
    User::create(1, "alex@example.com", "Alex", "Rivera", UserRole::Admin),
    User::create(2, "sam@example.com", "Sam", "Chen"),
  };
}

} // namespace adbidable::core::repositories
