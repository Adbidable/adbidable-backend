#pragma once

#include <App.h>

namespace adbidable::core::http {

/// Request callback for a non-TLS uWebSockets app.
using HttpHandler = void(uWS::HttpResponse<false>* response,
                         uWS::HttpRequest* request);

} // namespace adbidable::core::http
