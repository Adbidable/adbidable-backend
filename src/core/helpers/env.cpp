#include <charconv>
#include <cstdlib>
#include <string_view>

#include "env.hpp"

namespace adbidable::core::helpers::env {

std::expected<std::uint16_t, std::string> get_port(const char* variable) {
  const auto* value = std::getenv(variable);
  if (value == nullptr) {
    return 8080;
  }

  const std::string_view label{value};
  std::uint16_t port{};
  const auto end = label.data() + label.size();
  const auto [parsed_end, error] = std::from_chars(label.data(), end, port);

  if (error != std::errc{} || parsed_end != end || port == 0) {
    return std::unexpected(std::string{variable} +
                           " must be an integer between 1 and 65535");
  }

  return port;
}

} // namespace adbidable::core::helpers::env
