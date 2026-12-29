#pragma once

#include <string_view>

#include <gmock/gmock.h>

namespace adbidable::tests::mocks {

class MockRequest {
public:
  MOCK_METHOD(std::string_view, getParameter, (std::string_view));
};

} // namespace adbidable::tests::mocks
