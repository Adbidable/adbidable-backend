#pragma once

#include <cstddef>
#include <string>
#include <string_view>

#include "core/http/http_handler.hpp"
#include "core/services/BidRequestService.hpp"

namespace adbidable::apps::bidder {

namespace http = adbidable::core::http;
namespace services = adbidable::core::services;

class BidRequestHandler {
public:
  explicit BidRequestHandler(services::BidRequestService service)
      : service_(service) {}

  /// Collect a request body up to 1 MiB and echo the validated OpenRTB request
  /// together with its route hash, without running an auction.
  http::HttpHandler handle;

  void receive(auto* response, auto* request) const {
    response->onAborted([] {});
    // The request and its parameter views expire before the body callbacks.
    response->onData(
      [this, response, hash = std::string(request->getParameter("hash")),
       body = std::string{}](std::string_view chunk, bool last) mutable {
        if (chunk.size() > max_body_size - body.size()) {
          send(response, too_large());
          return;
        }

        body.append(chunk);
        if (last) {
          send(response, process(hash, body));
        }
      });
  }

private:
  static constexpr std::size_t max_body_size = 1024 * 1024;

  struct Reply {
    std::string_view status;
    std::string body;
    bool close = false;
  };

  Reply process(std::string_view hash, std::string_view body) const;
  static Reply too_large();

  static void send(auto* response, const Reply& reply) {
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

  services::BidRequestService service_;
};

} // namespace adbidable::apps::bidder
