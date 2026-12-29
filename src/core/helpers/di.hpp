#pragma once

#include <boost/di.hpp>

namespace adbidable::core::helpers::di {

using boost::di::make_injector;

template <typename Interface, typename Implementation>
[[nodiscard]] auto bind() {
  return boost::di::bind<Interface>.template to<Implementation>();
}

} // namespace adbidable::core::helpers::di
