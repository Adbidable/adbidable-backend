#include <utility>

#include "UsersService.hpp"

namespace adbidable::core::services {

UsersService::UsersService(
  std::unique_ptr<repositories::UsersRepository> repository)
    : repository_(std::move(repository)) {}

std::vector<structs::User> UsersService::list() const {
  return repository_->list();
}

} // namespace adbidable::core::services
