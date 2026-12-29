#pragma once

#include <expected>
#include <string>
#include <string_view>

namespace adbidable::core::services {

class BidRequestService {
public:
  struct Error {
    enum class Kind { InvalidRequest, SerializationFailure };
    Kind kind;
    std::string path;
    std::string message;
  };

  [[nodiscard]] std::expected<std::string, Error>
  process(std::string_view hash, std::string_view body) const;
};

} // namespace adbidable::core::services
