#pragma once

#include <string_view>

#include "core/structs/UserRole.hpp"

namespace adbidable::core::helpers::role {

[[nodiscard]] std::string_view to_label(structs::UserRole role) noexcept;
[[nodiscard]] structs::UserRole from_label(std::string_view label) noexcept;

} // namespace adbidable::core::helpers::role
