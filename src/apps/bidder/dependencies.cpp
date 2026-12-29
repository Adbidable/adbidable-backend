#include "dependencies.hpp"
#include "core/helpers/di.hpp"

namespace adbidable::apps::bidder {

namespace di = adbidable::core::helpers::di;

BidRequestHandler make_bid_request_handler() {
  return di::make_injector().create<BidRequestHandler>();
}

} // namespace adbidable::apps::bidder
