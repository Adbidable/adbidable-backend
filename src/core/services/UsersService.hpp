#pragma once

#include <memory>
#include <vector>

#include "core/repositories/UsersRepository.hpp"

namespace adbidable::core::services {

class UsersService {
public:
  explicit UsersService(
    std::unique_ptr<repositories::UsersRepository> repository);

  [[nodiscard]] std::vector<structs::User> list() const;

private:
  std::unique_ptr<repositories::UsersRepository> repository_;
};

} // namespace adbidable::core::services
