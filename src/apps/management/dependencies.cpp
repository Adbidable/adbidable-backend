#include "dependencies.hpp"
#include "core/helpers/di.hpp"
#include "core/repositories/DummyUsersRepository.hpp"
#include "core/repositories/UsersRepository.hpp"

namespace adbidable::apps::management {

namespace di = adbidable::core::helpers::di;

UsersHandler make_users_handler() {
  using core::repositories::DummyUsersRepository;
  using core::repositories::UsersRepository;

  const auto injector =
    di::make_injector(di::bind<UsersRepository, DummyUsersRepository>());
  return injector.create<UsersHandler>();
}

} // namespace adbidable::apps::management
