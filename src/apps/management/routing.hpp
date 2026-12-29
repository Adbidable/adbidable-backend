#pragma once

#include "core/http/router.hpp"

namespace adbidable::apps::management {

namespace http = adbidable::core::http;

void register_routes(http::Router& router);
void register_routes(uWS::App& app);

} // namespace adbidable::apps::management
