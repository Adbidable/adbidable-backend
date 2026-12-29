#include "HealthHandler.hpp"

namespace adbidable::apps::bidder {

void HealthHandler::handle(uWS::HttpResponse<false>* response,
                           uWS::HttpRequest*) {
  respond(response);
}

} // namespace adbidable::apps::bidder
