#include "routing.hpp"

namespace adbidable::apps::bidder {

template void register_routes(uWS::App& app, BidRequestHandler& bid_request);

} // namespace adbidable::apps::bidder
