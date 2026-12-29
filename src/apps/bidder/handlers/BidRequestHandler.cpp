#include <string_view>
#include <utility>

#include "BidRequestHandler.hpp"
#include "core/helpers/json.hpp"
#include "core/http/status_codes.hpp"

namespace adbidable::apps::bidder {

namespace json = adbidable::core::helpers::json;

void BidRequestHandler::handle(uWS::HttpResponse<false>* response,
                               uWS::HttpRequest* request) {
  receive(response, request);
}

BidRequestHandler::Reply
BidRequestHandler::process(std::string_view hash, std::string_view body) const {
  auto result = service_.process(hash, body);
  if (result) {
    return {.status = http::status::OK, .body = std::move(*result)};
  }

  const auto& error = result.error();
  if (error.kind == services::BidRequestService::Error::Kind::InvalidRequest) {
    return {
      .status = http::status::BadRequest,
      .body = json::serialize({
        {"path", error.path},
        {"message", error.message},
      }),
    };
  }

  return {
    .status = http::status::InternalServerError,
    .body = json::serialize({
      {"message", error.message},
    }),
  };
}

BidRequestHandler::Reply BidRequestHandler::too_large() {
  return {
    .status = http::status::PayloadTooLarge,
    .body = json::serialize({
      {"message", "BidRequest exceeds 1 MiB"},
    }),
    .close = true,
  };
}

} // namespace adbidable::apps::bidder
