#include "BidHandler.hpp"

namespace adbidable::apps::bidder {

void BidHandler::handle(uWS::HttpResponse<false>* response, uWS::HttpRequest*) {
  respond(response);
}

} // namespace adbidable::apps::bidder
