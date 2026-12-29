#include <vector>

#include "ortb/structs.hpp"
#include "support/ortb/json.hpp"

namespace adbidable::ortb::tests {

TEST(OpenRtbAuctionTest, ConvertsRequestAndResponseAcrossTheJsonBoundary) {
  const auto request = json::parse<structs::BidRequest>(R"json(
    {
      "id": "auction-123",
      "imp": [
        {
          "id": "slot-1",
          "banner": {"format": [{"w": 300, "h": 250}]},
          "bidfloor": 0.5,
          "pmp": {"deals": [{"id": "deal-1", "bidfloor": 1.0}]}
        },
        {
          "id": "slot-2",
          "video": {"mimes": ["video/mp4"], "poddedupe": [1, 3],
                    "durfloors": [{"mindur": 10, "maxdur": 30, "bidfloor": 2.0}]}
        }
      ],
      "site": {"domain": "example.test", "content": {"realtime": 1, "firstbroadcast": 1}},
      "source": {"schain": {"ver": "1.1", "complete": 2,
                            "nodes": [{"asi": "exchange.example", "sid": "seller"}]}},
      "user": {"data": [{"id": "provider", "cids": ["content-1"]}]},
      "regs": {"gpp": "test-consent", "gpp_sid": [7]}
    }
  )json");
  ASSERT_TRUE(request.has_value()) << request.error().path;
  ASSERT_EQ(request->imp.size(), 2);
  ASSERT_TRUE(request->imp.front().banner.has_value());
  ASSERT_TRUE(request->imp.front().banner->format.has_value());
  EXPECT_EQ(request->imp.front().banner->format->front().w, 300);
  EXPECT_EQ(request->source->schain->complete, 2);
  EXPECT_EQ(request->site->content->realtime, 1);

  const structs::BidResponse response{
    .id = request->id,
    .seatbid =
      std::vector<structs::SeatBid>{{.bid = {{.id = "bid-1",
                                              .impid = request->imp.front().id,
                                              .price = 1.25,
                                              .adm = "<div>creative</div>",
                                              .dealid = "deal-1"}},
                                     .seat = "buyer"}},
    .cur = "USD",
  };
  const auto serialized = json::serialize(response);
  ASSERT_TRUE(serialized.has_value()) << serialized.error().path;
  const auto received = json::parse<structs::BidResponse>(*serialized);
  ASSERT_TRUE(received.has_value()) << received.error().path;
  EXPECT_EQ(*received, response);
  EXPECT_EQ(received->id, request->id);
  EXPECT_EQ(received->seatbid->front().bid.front().impid,
            request->imp.front().id);
}

} // namespace adbidable::ortb::tests
