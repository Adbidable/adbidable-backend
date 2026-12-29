#pragma once

#include <cstdint>
#include <expected>
#include <string>

namespace adbidable::core::helpers::env {

[[nodiscard]] std::expected<std::uint16_t, std::string>
get_port(const char* variable);

} // namespace adbidable::core::helpers::env
