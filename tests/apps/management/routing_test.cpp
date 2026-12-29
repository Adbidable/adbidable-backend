#include <gmock/gmock.h>

#include "apps/management/handlers/HealthHandler.hpp"
#include "apps/management/handlers/UsersHandler.hpp"
#include "apps/management/routing.hpp"
#include "mocks/http/MockRouter.hpp"

namespace adbidable::apps::management {

TEST(ManagementRoutingTest, RegistersOnlyHealthAndUsersForGet) {
  using tests::mocks::calls;
  testing::StrictMock<tests::mocks::MockRouter> router;
  EXPECT_CALL(router, get("/health", calls<HealthHandler>()));
  EXPECT_CALL(router, get("/api/v1/users", calls<UsersHandler>()));
  register_routes(router);
}

} // namespace adbidable::apps::management
