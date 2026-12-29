#include "dependencies.hpp"
#include "core/helpers/di.hpp"
#include "handlers/BidRequestHandler.hpp"
#include "handlers/HealthHandler.hpp"

namespace adbidable::apps::bidder {

namespace di = adbidable::core::helpers::di;

Handlers make_handlers() {
  const auto injector = di::make_injector();
  return {
    .health_handler = di::make_callback<HealthHandler>(injector),
    .bid_request_handler = di::make_callback<BidRequestHandler>(injector),
  };
}

} // namespace adbidable::apps::bidder
