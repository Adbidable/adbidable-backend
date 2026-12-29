#pragma once

#include "core/http/http_handler.hpp"
#include "core/services/BidRequestService.hpp"

namespace adbidable::apps::bidder {

namespace http = adbidable::core::http;
namespace services = adbidable::core::services;

class BidRequestHandler {
public:
  explicit BidRequestHandler(services::BidRequestService service);

  void handle(http::Response* response, http::Request* request) const;

private:
  services::BidRequestService service_;
};

} // namespace adbidable::apps::bidder
