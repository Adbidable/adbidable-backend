#pragma once

#include <string_view>

#include <gtest/gtest.h>

#include "core/helpers/json.hpp"
#include "ortb/json.hpp"

namespace adbidable::ortb::tests {

template <typename T>
void expect_round_trip(std::string_view payload) {
  auto object = json::parse<T>(payload);
  ASSERT_TRUE(object.has_value())
    << object.error().path << ": " << object.error().message;

  const auto expected = core::helpers::json::parse(payload);
  ASSERT_TRUE(expected) << expected.error().message;

  auto output = json::to_json(*object);
  ASSERT_TRUE(output.has_value())
    << output.error().path << ": " << output.error().message;
  EXPECT_EQ(*output, *expected);

  auto serialized = json::serialize(*object);
  ASSERT_TRUE(serialized.has_value()) << serialized.error().path;
  auto decoded = json::parse<T>(*serialized);
  ASSERT_TRUE(decoded.has_value()) << decoded.error().path;
  EXPECT_EQ(*decoded, *object);
}

template <typename T>
void expect_parse_error(std::string_view payload, std::string_view path) {
  const auto result = json::parse<T>(payload);
  ASSERT_FALSE(result.has_value());
  EXPECT_EQ(result.error().path, path);
}

} // namespace adbidable::ortb::tests
