#include <gtest/gtest.h>

#include "core/http/http_handler.hpp"

namespace adbidable::core::http {

TEST(HttpHandlerTest, RegistersGetAndPostThroughCoreHttp) {
  uWS::App app;
  ASSERT_FALSE(app.constructorFailed());

  HttpHandler* handler = [](uWS::HttpResponse<false>* response,
                            uWS::HttpRequest*) { response->end(); };
  app.get("/health", handler);
  app.post("/bid", handler);
}

} // namespace adbidable::core::http
