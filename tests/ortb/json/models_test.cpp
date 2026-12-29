#include <iterator>
#include <set>
#include <string_view>

#include <gtest/gtest.h>

namespace adbidable::ortb::tests {

TEST(OpenRtbModelsTest, RegistersEachModelOnce) {
  constexpr std::string_view names[] = {
#define ORTB_MODEL(Type) #Type,
#include "ortb/json/models.inc"
#undef ORTB_MODEL
  };
  const std::set<std::string_view> unique(std::begin(names), std::end(names));
  EXPECT_EQ(unique.size(), std::size(names));
  EXPECT_TRUE(unique.contains("BidRequest"));
  EXPECT_TRUE(unique.contains("BidResponse"));
}

} // namespace adbidable::ortb::tests
