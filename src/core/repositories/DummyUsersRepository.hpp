#pragma once

#include <vector>

#include "UsersRepository.hpp"

namespace adbidable::core::repositories {

class DummyUsersRepository final : public UsersRepository {
public:
  [[nodiscard]] std::vector<structs::User> list() const override;
};

} // namespace adbidable::core::repositories
