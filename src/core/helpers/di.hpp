#pragma once

#include <memory>
#include <utility>

#include <boost/di.hpp>

namespace adbidable::core::helpers::di {

using boost::di::make_injector;

template <typename Interface, typename Implementation>
[[nodiscard]] auto bind() {
  return boost::di::bind<Interface>.template to<Implementation>();
}

template <typename Handler>
class Callback {
public:
  explicit Callback(Handler&& handler)
      : handler_(std::make_shared<Handler>(std::move(handler))) {}

  decltype(auto) operator()(auto&&... args) const {
    return handler_->handle(std::forward<decltype(args)>(args)...);
  }

private:
  std::shared_ptr<Handler> handler_;
};

template <typename Handler>
[[nodiscard]] auto make_callback(const auto& injector) {
  // Creating the handler by value avoids Boost.DI's shared_ptr singleton scope.
  return Callback<Handler>{injector.template create<Handler>()};
}

} // namespace adbidable::core::helpers::di
