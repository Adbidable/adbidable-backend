#include <ostream>
#include <utility>

#include "User.hpp"
#include "UserRole.hpp"
#include "core/helpers/role.hpp"

namespace adbidable::core::structs {

User User::create(std::int64_t id, std::string email, std::string first_name,
                  std::string last_name, UserRole role) {
  const auto now = std::chrono::system_clock::now();
  return User{
    .id = id,
    .email = std::move(email),
    .first_name = std::move(first_name),
    .last_name = std::move(last_name),
    .role = role,
    .created_at = now,
    .updated_at = now,
  };
}

bool User::is_root() const noexcept {
  return role == UserRole::Root;
}

bool User::is_enabled() const noexcept {
  return active && !deleted;
}

bool User::can_manage_admins() const noexcept {
  return is_enabled() && is_root();
}

bool User::can_manage_users() const noexcept {
  return is_enabled() && (is_root() || role == UserRole::Admin);
}

std::string_view User::role_label() const noexcept {
  return helpers::role::to_label(role);
}

std::ostream& operator<<(std::ostream& out, const User& user) {
  out << "User{id: " << user.id << ", name: " << user.first_name << ' '
      << user.last_name << ", email: " << user.email
      << ", role: " << user.role_label()
      << ", active: " << (user.active ? "true" : "false")
      << ", deleted: " << (user.deleted ? "true" : "false") << '}';
  return out;
}

} // namespace adbidable::core::structs
