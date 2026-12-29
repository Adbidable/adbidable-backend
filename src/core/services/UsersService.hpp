#pragma once

#include <memory>
#include <utility>
#include <vector>

#include "core/repositories/UsersRepository.hpp"

namespace adbidable::core::services {

class UsersService {
public:
  explicit UsersService(
    std::unique_ptr<repositories::UsersRepository> repository)
      : repository_(std::move(repository)) {}

  [[nodiscard]] std::vector<structs::User> list() const {
    return repository_->list();
  }

private:
  std::unique_ptr<repositories::UsersRepository> repository_;
};

} // namespace adbidable::core::services
