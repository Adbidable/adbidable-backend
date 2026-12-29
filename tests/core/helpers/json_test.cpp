#include <string>

#include <gtest/gtest.h>

#include "core/helpers/json.hpp"

namespace adbidable::core::helpers::json {

TEST(JsonTest, ParsesLastDuplicateKeyAndNestedValues) {
  const auto value = parse(R"({"id":1,"\u0069d":2,"items":[{"x":3,"x":4}]})");
  ASSERT_TRUE(value);
  EXPECT_EQ(value->at("id"), 2);
  EXPECT_EQ(value->at_pointer("/items/0/x"), 4);
}

TEST(JsonTest, ReportsRootErrorsForInvalidDocuments) {
  for (const auto* input : {"", " ", "{", "[] null", "[1,]", "1e400",
                            R"({"ext":[{"n":-1e400}]})"}) {
    SCOPED_TRACE(input);
    const auto value = parse(input);
    ASSERT_FALSE(value);
    EXPECT_EQ(value.error().path, "$");
    EXPECT_FALSE(value.error().message.empty());
  }
}

TEST(JsonTest, LimitsNestingToOneThousandLevels) {
  const auto nested = std::string(1000, '[') + "0" + std::string(1000, ']');
  EXPECT_TRUE(parse(nested));
  EXPECT_FALSE(parse("[" + nested + "]"));
}

TEST(JsonTest, PreservesPrecisionAndEscapedText) {
  const auto parsed = parse(R"([1.2345678901234567,"one\ntwo",null])");
  ASSERT_TRUE(parsed);
  EXPECT_EQ(parsed->at(0).as_double(), 1.2345678901234567);
  EXPECT_EQ(parsed->at(1), "one\ntwo");
  EXPECT_TRUE(parsed->at(2).is_null());
  const auto round_trip = parse(serialize(*parsed));
  ASSERT_TRUE(round_trip);
  EXPECT_EQ(*round_trip, *parsed);
}

TEST(JsonTest, SerializesObjectsArraysAndScalars) {
  const Object object = {
    {"users", Array{1, 2}},
  };
  EXPECT_EQ(serialize(object), R"({"users":[1,2]})");
  EXPECT_EQ(serialize(Array{}), "[]");
  EXPECT_EQ(serialize(nullptr), "null");
}

} // namespace adbidable::core::helpers::json
