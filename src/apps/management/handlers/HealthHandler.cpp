#include "HealthHandler.hpp"

namespace adbidable::apps::management {

void HealthHandler::handle(uWS::HttpResponse<false>* response,
                           uWS::HttpRequest*) {
  respond(response);
}

} // namespace adbidable::apps::management
