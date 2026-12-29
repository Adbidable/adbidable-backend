#include "role.hpp"
#include "core/structs/UserRole.hpp"

namespace adbidable::core::helpers::role {

using structs::UserRole;

std::string_view to_label(UserRole role) noexcept {
  switch (role) {
  case UserRole::Root:
    return "root";
  case UserRole::Admin:
    return "admin";
  case UserRole::None:
    return "none";
  }
  return "none";
}

UserRole from_label(std::string_view label) noexcept {
  if (label == "root") {
    return UserRole::Root;
  }
  if (label == "admin") {
    return UserRole::Admin;
  }
  return UserRole::None;
}

} // namespace adbidable::core::helpers::role
