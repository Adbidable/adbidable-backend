#pragma once

#include "handlers/BidRequestHandler.hpp"

namespace adbidable::apps::bidder {

[[nodiscard]] BidRequestHandler make_bid_request_handler();

} // namespace adbidable::apps::bidder
