#pragma once

#include "handlers/UsersHandler.hpp"

namespace adbidable::apps::management {

[[nodiscard]] UsersHandler make_users_handler();

} // namespace adbidable::apps::management
