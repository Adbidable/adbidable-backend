#pragma once

#include <vector>

#include "core/structs/User.hpp"

namespace adbidable::core::repositories {

class UsersRepository {
public:
  virtual ~UsersRepository() = default;
  [[nodiscard]] virtual std::vector<structs::User> list() const = 0;
};

} // namespace adbidable::core::repositories
