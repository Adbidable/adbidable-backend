#include <gmock/gmock.h>

#include "apps/management/dependencies.hpp"
#include "apps/management/routing.hpp"
#include "mocks/http/MockRouter.hpp"

namespace adbidable::apps::management {

TEST(ManagementRoutingTest, RegistersOnlyHealthAndUsersForGet) {
  testing::StrictMock<tests::mocks::MockRouter> router;
  auto users = make_users_handler();
  EXPECT_CALL(router,
              get("/health", tests::mocks::calls(HealthHandler::handle)));
  EXPECT_CALL(router, get("/api/v1/users", testing::_));
  register_routes(router, users);
}

} // namespace adbidable::apps::management
