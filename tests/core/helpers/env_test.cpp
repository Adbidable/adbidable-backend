#include <cstdlib>
#include <string>
#include <string_view>

#include <gtest/gtest.h>

#include "core/helpers/env.hpp"

namespace adbidable::core::helpers::env {

namespace {
constexpr auto test_variable = "ADBIDABLE_TEST_PORT";

class EnvTest : public testing::Test {
protected:
  void SetUp() override {
    ASSERT_EQ(unsetenv(test_variable), 0);
  }

  void TearDown() override {
    EXPECT_EQ(unsetenv(test_variable), 0);
  }
};
} // namespace

TEST_F(EnvTest, MissingPortUsesDefault) {
  const auto port = get_port(test_variable);
  ASSERT_TRUE(port.has_value());
  EXPECT_EQ(*port, 8080);
}

TEST_F(EnvTest, AcceptsValidPortValues) {
  for (const auto value : {1, 8081, 65535}) {
    const auto label = std::to_string(value);
    ASSERT_EQ(setenv(test_variable, label.c_str(), 1), 0);
    const auto port = get_port(test_variable);
    ASSERT_TRUE(port.has_value());
    EXPECT_EQ(*port, value);
  }
}

TEST_F(EnvTest, RejectsInvalidPortValues) {
  for (const auto* value :
       {"", "0", "-1", "65536", "abc", "8080abc", " 8080", "8080 ", "1e3"}) {
    SCOPED_TRACE(value);
    ASSERT_EQ(setenv(test_variable, value, 1), 0);
    const auto port = get_port(test_variable);
    ASSERT_FALSE(port.has_value());
    EXPECT_NE(port.error().find(test_variable), std::string::npos);
  }
}

} // namespace adbidable::core::helpers::env
