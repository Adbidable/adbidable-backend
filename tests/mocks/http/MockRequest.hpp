#pragma once

#include <string_view>

#include <gmock/gmock.h>

#include "core/http/http_handler.hpp"

namespace adbidable::tests::mocks {

class MockRequest : public core::http::Request {
public:
  MOCK_METHOD(std::string_view, getParameter, (std::string_view), (override));
};

} // namespace adbidable::tests::mocks
