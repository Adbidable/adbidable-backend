#include <gtest/gtest.h>

#include "core/http/router.hpp"

namespace adbidable::core::http {

TEST(UwsRouterTest, RegistersGetAndPostThroughCoreHttp) {
  uWS::App app;
  ASSERT_FALSE(app.constructorFailed());

  UwsRouter router(app);
  Callback handler = [](Response* response, Request*) { response->end(); };
  router.get("/health", handler);
  router.post("/bid", handler);
}

} // namespace adbidable::core::http
