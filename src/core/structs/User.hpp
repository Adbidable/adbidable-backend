#pragma once

#include <chrono>
#include <cstdint>
#include <iosfwd>
#include <string>
#include <string_view>

#include "UserRole.hpp"

namespace adbidable::core::structs {

struct User {
  [[nodiscard]] static User create(std::int64_t id, std::string email,
                                   std::string first_name,
                                   std::string last_name,
                                   UserRole role = UserRole::None);

  std::int64_t id{};
  std::string email;
  std::string first_name;
  std::string last_name;
  UserRole role{UserRole::None};

  bool active{true};
  bool deleted{false};

  std::chrono::system_clock::time_point created_at{};
  std::chrono::system_clock::time_point updated_at{};

  bool operator==(const User&) const = default;

  [[nodiscard]] bool is_root() const noexcept;
  [[nodiscard]] bool is_enabled() const noexcept;
  [[nodiscard]] bool can_manage_admins() const noexcept;
  [[nodiscard]] bool can_manage_users() const noexcept;

  [[nodiscard]] std::string_view role_label() const noexcept;
};

std::ostream& operator<<(std::ostream& out, const User& user);

} // namespace adbidable::core::structs
