#pragma once

#include <functional>
#include <string_view>

#include <gmock/gmock.h>

#include "core/http/http_handler.hpp"

namespace adbidable::tests::mocks {

class MockRouter {
public:
  using Callback = std::function<core::http::HttpHandler>;

  MOCK_METHOD(void, get, (std::string_view, Callback));
  MOCK_METHOD(void, post, (std::string_view, Callback));
};

inline auto calls(core::http::HttpHandler* expected) {
  return testing::Truly([expected](const MockRouter::Callback& callback) {
    const auto target = callback.target<core::http::HttpHandler*>();
    return target && *target == expected;
  });
}

} // namespace adbidable::tests::mocks
