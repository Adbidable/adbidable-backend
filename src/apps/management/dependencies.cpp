#include "dependencies.hpp"
#include "core/helpers/di.hpp"
#include "core/repositories/DummyUsersRepository.hpp"
#include "core/repositories/UsersRepository.hpp"
#include "handlers/HealthHandler.hpp"
#include "handlers/UsersHandler.hpp"

namespace adbidable::apps::management {

namespace di = adbidable::core::helpers::di;

Handlers make_handlers() {
  using core::repositories::DummyUsersRepository;
  using core::repositories::UsersRepository;

  const auto injector =
    di::make_injector(di::bind<UsersRepository, DummyUsersRepository>());
  return {
    .health_handler = di::make_callback<HealthHandler>(injector),
    .users_handler = di::make_callback<UsersHandler>(injector),
  };
}

} // namespace adbidable::apps::management
