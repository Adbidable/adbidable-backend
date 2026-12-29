#include <expected>
#include <string>
#include <string_view>
#include <utility>

#include "BidRequestService.hpp"
#include "core/helpers/json.hpp"
#include "ortb/json.hpp"
#include "ortb/structs/BidRequest.hpp"

namespace adbidable::core::services {

std::expected<std::string, BidRequestService::Error>
BidRequestService::process(std::string_view hash, std::string_view body) const {
  const auto request = ortb::json::parse<ortb::structs::BidRequest>(body);
  if (!request) {
    return std::unexpected(Error{
      .kind = Error::Kind::InvalidRequest,
      .path = request.error().path,
      .message = request.error().message,
    });
  }

  auto document = ortb::json::to_json(*request);
  if (!document) {
    return std::unexpected(Error{
      .kind = Error::Kind::SerializationFailure,
      .path = {},
      .message = "Failed to serialize BidRequest",
    });
  }

  return helpers::json::serialize({
    {"hash", hash},
    {"body", std::move(*document)},
  });
}

} // namespace adbidable::core::services
