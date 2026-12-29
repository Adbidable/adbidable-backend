#pragma once

#include <vector>

#include <gmock/gmock.h>

#include "core/repositories/UsersRepository.hpp"

namespace adbidable::tests::mocks {

class MockUsersRepository : public core::repositories::UsersRepository {
public:
  MOCK_METHOD(std::vector<core::structs::User>, list, (), (const, override));
};

} // namespace adbidable::tests::mocks
