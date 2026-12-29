#include <cstddef>
#include <string>
#include <string_view>
#include <utility>

#include "BidRequestHandler.hpp"
#include "core/helpers/json.hpp"
#include "core/http/status_codes.hpp"

namespace adbidable::apps::bidder {
namespace {

namespace json = adbidable::core::helpers::json;

struct Reply {
  std::string_view status;
  std::string body;
  bool close = false;
};

// clang-format off
Reply process(
  const services::BidRequestService& service,
  std::string_view hash,
  std::string_view body
) {
  // clang-format on
  auto result = service.process(hash, body);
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

Reply too_large() {
  return {
    .status = http::status::PayloadTooLarge,
    .body = json::serialize({
      {"message", "BidRequest exceeds 1 MiB"},
    }),
    .close = true,
  };
}

void send(http::Response* response, const Reply& reply) {
  response->cork([response, &reply] {
    // clang-format off
    response
      ->writeStatus(reply.status)
      ->writeHeader("Content-Type", "application/json")
      ->writeHeader("Cache-Control", "no-store")
      ->end(reply.body, reply.close);
    // clang-format on
  });
}

} // namespace

BidRequestHandler::BidRequestHandler(services::BidRequestService service)
    : service_(std::move(service)) {}

void BidRequestHandler::handle(http::Response* response,
                               http::Request* request) const {
  response->onAborted([] {});
  // The request and its parameter views expire before the body callbacks.
  response->onData([this, hash = std::string(request->getParameter("hash")),
                    body = std::string{}](http::Response* current,
                                          std::string_view chunk,
                                          bool last) mutable {
    constexpr std::size_t max_body_size = 1024 * 1024;
    if (chunk.size() > max_body_size - body.size()) {
      send(current, too_large());
      return;
    }

    body.append(chunk);
    if (last) {
      // clang-format off
      send(
        current,
        process(service_, hash, body)
      );
      // clang-format on
    }
  });
}

} // namespace adbidable::apps::bidder
