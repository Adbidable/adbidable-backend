#pragma once

#include <string_view>

#include <gmock/gmock.h>

#include "core/helpers/di.hpp"
#include "core/http/router.hpp"

namespace adbidable::tests::mocks {

class MockRouter : public core::http::Router {
public:
  using Callback = core::http::Callback;

  MOCK_METHOD(void, get, (std::string_view, Callback), (override));
  MOCK_METHOD(void, post, (std::string_view, Callback), (override));
};

template <typename Handler>
auto calls() {
  return testing::Truly([](const MockRouter::Callback& callback) {
    return callback.target<core::helpers::di::Callback<Handler>>() != nullptr;
  });
}

} // namespace adbidable::tests::mocks
