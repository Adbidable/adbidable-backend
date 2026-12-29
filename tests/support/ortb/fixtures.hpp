#pragma once

#include <string_view>

namespace adbidable::ortb::tests::fixtures {

inline constexpr std::string_view App = R"json({
  "id": "App_id",
  "name": "App_name",
  "bundle": "App_bundle",
  "domain": "App_domain",
  "storeurl": "App_storeurl",
  "cattax": 6,
  "cat": [
    "App_cat"
  ],
  "sectioncat": [
    "App_sectioncat"
  ],
  "pagecat": [
    "App_pagecat"
  ],
  "ver": "App_ver",
  "privacypolicy": 11,
  "paid": 12,
  "publisher": {},
  "content": {},
  "keywords": "App_keywords",
  "kwarray": [
    "App_kwarray"
  ],
  "inventorypartnerdomain": "App_inventorypartnerdomain",
  "ext": {
    "partner": {
      "test": "App",
      "value": 17
    },
    "tags": [
      "one",
      "two"
    ],
    "empty": []
  }
})json";

inline constexpr std::string_view Audio = R"json({
  "mimes": [
    "Audio_mimes"
  ],
  "minduration": 2,
  "maxduration": 3,
  "poddur": 4,
  "protocols": [
    5
  ],
  "startdelay": 6,
  "rqddurs": [
    7
  ],
  "podid": "Audio_podid",
  "podseq": 9,
  "sequence": 10,
  "slotinpod": 11,
  "mincpmpersec": 11.125,
  "battr": [
    13
  ],
  "maxextended": 14,
  "minbitrate": 15,
  "maxbitrate": 16,
  "delivery": [
    17
  ],
  "companionad": [
    {}
  ],
  "api": [
    19
  ],
  "companiontype": [
    20
  ],
  "maxseq": 21,
  "feed": 22,
  "stitched": 23,
  "nvol": 24,
  "durfloors": [
    {}
  ],
  "ext": {
    "partner": {
      "test": "Audio",
      "value": 25
    },
    "tags": [
      "one",
      "two"
    ],
    "empty": []
  }
})json";

inline constexpr std::string_view Banner = R"json({
  "format": [
    {}
  ],
  "w": 2,
  "h": 3,
  "btype": [
    4
  ],
  "battr": [
    5
  ],
  "pos": 6,
  "mimes": [
    "Banner_mimes"
  ],
  "topframe": 8,
  "expdir": [
    9
  ],
  "api": [
    10
  ],
  "id": "Banner_id",
  "vcm": 12,
  "ext": {
    "partner": {
      "test": "Banner",
      "value": 12
    },
    "tags": [
      "one",
      "two"
    ],
    "empty": []
  }
})json";

inline constexpr std::string_view Bid = R"json({
  "id": "Bid_id",
  "impid": "Bid_impid",
  "price": 2.125,
  "nurl": "Bid_nurl",
  "burl": "Bid_burl",
  "lurl": "Bid_lurl",
  "adm": "Bid_adm",
  "adid": "Bid_adid",
  "adomain": [
    "Bid_adomain"
  ],
  "bundle": "Bid_bundle",
  "iurl": "Bid_iurl",
  "cid": "Bid_cid",
  "crid": "Bid_crid",
  "tactic": "Bid_tactic",
  "cattax": 15,
  "cat": [
    "Bid_cat"
  ],
  "attr": [
    17
  ],
  "apis": [
    18
  ],
  "api": 19,
  "protocol": 20,
  "qagmediarating": 21,
  "language": "Bid_language",
  "langb": "Bid_langb",
  "dealid": "Bid_dealid",
  "w": 25,
  "h": 26,
  "wratio": 27,
  "hratio": 28,
  "exp": 29,
  "dur": 30,
  "mtype": 31,
  "slotinpod": 32,
  "ext": {
    "partner": {
      "test": "Bid",
      "value": 32
    },
    "tags": [
      "one",
      "two"
    ],
    "empty": []
  }
})json";

inline constexpr std::string_view BidRequest = R"json({
  "id": "BidRequest_id",
  "imp": [
    {
      "id": "Imp_id"
    }
  ],
  "site": {},
  "device": {},
  "user": {},
  "test": 8,
  "at": 9,
  "tmax": 10,
  "wseat": [
    "BidRequest_wseat"
  ],
  "bseat": [
    "BidRequest_bseat"
  ],
  "allimps": 13,
  "cur": [
    "USD"
  ],
  "wlang": [
    "BidRequest_wlang"
  ],
  "wlangb": [
    "BidRequest_wlangb"
  ],
  "acat": [
    "BidRequest_acat"
  ],
  "bcat": [
    "BidRequest_bcat"
  ],
  "cattax": 19,
  "badv": [
    "BidRequest_badv"
  ],
  "bapp": [
    "BidRequest_bapp"
  ],
  "source": {},
  "regs": {},
  "ext": {
    "partner": {
      "test": "BidRequest",
      "value": 23
    },
    "tags": [
      "one",
      "two"
    ],
    "empty": []
  }
})json";

inline constexpr std::string_view BidResponse = R"json({
  "id": "BidResponse_id",
  "seatbid": [
    {
      "bid": [
        {
          "id": "Bid_id",
          "impid": "Bid_impid",
          "price": 2.125
        }
      ]
    }
  ],
  "bidid": "BidResponse_bidid",
  "cur": "USD",
  "customdata": "BidResponse_customdata",
  "nbr": 6,
  "ext": {
    "partner": {
      "test": "BidResponse",
      "value": 6
    },
    "tags": [
      "one",
      "two"
    ],
    "empty": []
  }
})json";

inline constexpr std::string_view BrandVersion = R"json({
  "brand": "BrandVersion_brand",
  "version": [
    "BrandVersion_version"
  ],
  "ext": {
    "partner": {
      "test": "BrandVersion",
      "value": 2
    },
    "tags": [
      "one",
      "two"
    ],
    "empty": []
  }
})json";

inline constexpr std::string_view Channel = R"json({
  "id": "Channel_id",
  "name": "Channel_name",
  "domain": "Channel_domain",
  "ext": {
    "partner": {
      "test": "Channel",
      "value": 3
    },
    "tags": [
      "one",
      "two"
    ],
    "empty": []
  }
})json";

inline constexpr std::string_view Content = R"json({
  "id": "Content_id",
  "episode": 2,
  "title": "Content_title",
  "series": "Content_series",
  "season": "Content_season",
  "artist": "Content_artist",
  "genre": "Content_genre",
  "gtax": 8,
  "genres": [
    "Content_genres"
  ],
  "album": "Content_album",
  "isrc": "Content_isrc",
  "producer": {},
  "url": "Content_url",
  "cattax": 14,
  "cat": [
    "Content_cat"
  ],
  "prodq": 16,
  "context": 17,
  "contentrating": "Content_contentrating",
  "userrating": "Content_userrating",
  "qagmediarating": 20,
  "keywords": "Content_keywords",
  "kwarray": [
    "Content_kwarray"
  ],
  "livestream": 23,
  "sourcerelationship": 24,
  "len": 25,
  "language": "Content_language",
  "langb": "Content_langb",
  "embeddable": 28,
  "data": [
    {}
  ],
  "network": {},
  "channel": {},
  "realtime": 32,
  "firstbroadcast": 33,
  "ext": {
    "partner": {
      "test": "Content",
      "value": 33
    },
    "tags": [
      "one",
      "two"
    ],
    "empty": []
  }
})json";

inline constexpr std::string_view DOOH = R"json({
  "id": "DOOH_id",
  "name": "DOOH_name",
  "venuetype": [
    "DOOH_venuetype"
  ],
  "venuetypetax": 4,
  "publisher": {},
  "domain": "DOOH_domain",
  "keywords": "DOOH_keywords",
  "content": {},
  "ext": {
    "partner": {
      "test": "DOOH",
      "value": 8
    },
    "tags": [
      "one",
      "two"
    ],
    "empty": []
  }
})json";

inline constexpr std::string_view Data = R"json({
  "id": "Data_id",
  "name": "Data_name",
  "cids": [
    "Data_cids"
  ],
  "segment": [
    {}
  ],
  "ext": {
    "partner": {
      "test": "Data",
      "value": 4
    },
    "tags": [
      "one",
      "two"
    ],
    "empty": []
  }
})json";

inline constexpr std::string_view Deal = R"json({
  "id": "Deal_id",
  "bidfloor": 1.125,
  "bidfloorcur": "USD",
  "at": 4,
  "wseat": [
    "Deal_wseat"
  ],
  "wadomain": [
    "Deal_wadomain"
  ],
  "guar": 7,
  "mincpmpersec": 7.125,
  "durfloors": [
    {}
  ],
  "ext": {
    "partner": {
      "test": "Deal",
      "value": 9
    },
    "tags": [
      "one",
      "two"
    ],
    "empty": []
  }
})json";

inline constexpr std::string_view Device = R"json({
  "geo": {},
  "dnt": 2,
  "lmt": 3,
  "ua": "Device_ua",
  "sua": {},
  "ip": "Device_ip",
  "ipv6": "Device_ipv6",
  "devicetype": 8,
  "make": "Device_make",
  "model": "Device_model",
  "os": "Device_os",
  "osv": "Device_osv",
  "hwv": "Device_hwv",
  "h": 14,
  "w": 15,
  "ppi": 16,
  "pxratio": 16.125,
  "js": 18,
  "geofetch": 19,
  "flashver": "Device_flashver",
  "language": "Device_language",
  "langb": "Device_langb",
  "carrier": "Device_carrier",
  "mccmnc": "Device_mccmnc",
  "connectiontype": 25,
  "ifa": "Device_ifa",
  "didsha1": "Device_didsha1",
  "didmd5": "Device_didmd5",
  "dpidsha1": "Device_dpidsha1",
  "dpidmd5": "Device_dpidmd5",
  "macsha1": "Device_macsha1",
  "macmd5": "Device_macmd5",
  "ext": {
    "partner": {
      "test": "Device",
      "value": 32
    },
    "tags": [
      "one",
      "two"
    ],
    "empty": []
  }
})json";

inline constexpr std::string_view DurFloors = R"json({
  "mindur": 1,
  "maxdur": 2,
  "bidfloor": 2.125,
  "ext": {
    "partner": {
      "test": "DurFloors",
      "value": 3
    },
    "tags": [
      "one",
      "two"
    ],
    "empty": []
  }
})json";

inline constexpr std::string_view EID = R"json({
  "inserter": "EID_inserter",
  "source": "EID_source",
  "matcher": "EID_matcher",
  "mm": 4,
  "uids": [
    {}
  ],
  "ext": {
    "partner": {
      "test": "EID",
      "value": 5
    },
    "tags": [
      "one",
      "two"
    ],
    "empty": []
  }
})json";

inline constexpr std::string_view Format = R"json({
  "w": 1,
  "h": 2,
  "wratio": 3,
  "hratio": 4,
  "wmin": 5,
  "ext": {
    "partner": {
      "test": "Format",
      "value": 5
    },
    "tags": [
      "one",
      "two"
    ],
    "empty": []
  }
})json";

inline constexpr std::string_view Geo = R"json({
  "lat": 0.125,
  "lon": 1.125,
  "type": 3,
  "accuracy": 4,
  "lastfix": 5,
  "ipservice": 6,
  "country": "Geo_country",
  "region": "Geo_region",
  "regionfips104": "Geo_regionfips104",
  "metro": "Geo_metro",
  "city": "Geo_city",
  "zip": "Geo_zip",
  "utcoffset": 13,
  "ext": {
    "partner": {
      "test": "Geo",
      "value": 13
    },
    "tags": [
      "one",
      "two"
    ],
    "empty": []
  }
})json";

inline constexpr std::string_view Imp = R"json({
  "id": "Imp_id",
  "metric": [
    {
      "type": "Metric_type",
      "value": 1.125
    }
  ],
  "banner": {},
  "video": {
    "mimes": [
      "Video_mimes"
    ]
  },
  "audio": {
    "mimes": [
      "Audio_mimes"
    ]
  },
  "native": {
    "request": "{\"assets\":[{\"id\":1}]}"
  },
  "pmp": {},
  "displaymanager": "Imp_displaymanager",
  "displaymanagerver": "Imp_displaymanagerver",
  "instl": 10,
  "tagid": "Imp_tagid",
  "bidfloor": 11.125,
  "bidfloorcur": "USD",
  "clickbrowser": 14,
  "secure": 15,
  "iframebuster": [
    "Imp_iframebuster"
  ],
  "rwdd": 17,
  "ssai": 18,
  "exp": 19,
  "qty": {
    "multiplier": 0.125
  },
  "dt": 20.125,
  "refresh": {},
  "ext": {
    "partner": {
      "test": "Imp",
      "value": 22
    },
    "tags": [
      "one",
      "two"
    ],
    "empty": []
  }
})json";

inline constexpr std::string_view Metric = R"json({
  "type": "Metric_type",
  "value": 1.125,
  "vendor": "Metric_vendor",
  "ext": {
    "partner": {
      "test": "Metric",
      "value": 3
    },
    "tags": [
      "one",
      "two"
    ],
    "empty": []
  }
})json";

inline constexpr std::string_view Native = R"json({
  "request": "{\"assets\":[{\"id\":1}]}",
  "ver": "Native_ver",
  "api": [
    3
  ],
  "battr": [
    4
  ],
  "ext": {
    "partner": {
      "test": "Native",
      "value": 4
    },
    "tags": [
      "one",
      "two"
    ],
    "empty": []
  }
})json";

inline constexpr std::string_view Network = R"json({
  "id": "Network_id",
  "name": "Network_name",
  "domain": "Network_domain",
  "ext": {
    "partner": {
      "test": "Network",
      "value": 3
    },
    "tags": [
      "one",
      "two"
    ],
    "empty": []
  }
})json";

inline constexpr std::string_view Pmp = R"json({
  "private_auction": 1,
  "deals": [
    {
      "id": "Deal_id"
    }
  ],
  "ext": {
    "partner": {
      "test": "Pmp",
      "value": 2
    },
    "tags": [
      "one",
      "two"
    ],
    "empty": []
  }
})json";

inline constexpr std::string_view Producer = R"json({
  "id": "Producer_id",
  "name": "Producer_name",
  "cattax": 3,
  "cat": [
    "Producer_cat"
  ],
  "domain": "Producer_domain",
  "ext": {
    "partner": {
      "test": "Producer",
      "value": 5
    },
    "tags": [
      "one",
      "two"
    ],
    "empty": []
  }
})json";

inline constexpr std::string_view Publisher = R"json({
  "id": "Publisher_id",
  "name": "Publisher_name",
  "cattax": 3,
  "cat": [
    "Publisher_cat"
  ],
  "domain": "Publisher_domain",
  "ext": {
    "partner": {
      "test": "Publisher",
      "value": 5
    },
    "tags": [
      "one",
      "two"
    ],
    "empty": []
  }
})json";

inline constexpr std::string_view Qty = R"json({
  "multiplier": 0.125,
  "sourcetype": 1,
  "vendor": "Qty_vendor",
  "ext": {
    "partner": {
      "test": "Qty",
      "value": 3
    },
    "tags": [
      "one",
      "two"
    ],
    "empty": []
  }
})json";

inline constexpr std::string_view RefSettings = R"json({
  "reftype": 1,
  "minint": 2,
  "ext": {
    "partner": {
      "test": "RefSettings",
      "value": 2
    },
    "tags": [
      "one",
      "two"
    ],
    "empty": []
  }
})json";

inline constexpr std::string_view Refresh = R"json({
  "refsettings": [
    {}
  ],
  "count": 2,
  "ext": {
    "partner": {
      "test": "Refresh",
      "value": 2
    },
    "tags": [
      "one",
      "two"
    ],
    "empty": []
  }
})json";

inline constexpr std::string_view Regs = R"json({
  "coppa": 1,
  "gdpr": 2,
  "us_privacy": "Regs_us_privacy",
  "gpp": "Regs_gpp",
  "gpp_sid": [
    5
  ],
  "ext": {
    "partner": {
      "test": "Regs",
      "value": 5
    },
    "tags": [
      "one",
      "two"
    ],
    "empty": []
  }
})json";

inline constexpr std::string_view SeatBid = R"json({
  "bid": [
    {
      "id": "Bid_id",
      "impid": "Bid_impid",
      "price": 2.125
    }
  ],
  "seat": "SeatBid_seat",
  "group": 3,
  "ext": {
    "partner": {
      "test": "SeatBid",
      "value": 3
    },
    "tags": [
      "one",
      "two"
    ],
    "empty": []
  }
})json";

inline constexpr std::string_view Segment = R"json({
  "id": "Segment_id",
  "name": "Segment_name",
  "value": "Segment_value",
  "ext": {
    "partner": {
      "test": "Segment",
      "value": 3
    },
    "tags": [
      "one",
      "two"
    ],
    "empty": []
  }
})json";

inline constexpr std::string_view Site = R"json({
  "id": "Site_id",
  "name": "Site_name",
  "domain": "Site_domain",
  "cattax": 4,
  "cat": [
    "Site_cat"
  ],
  "sectioncat": [
    "Site_sectioncat"
  ],
  "pagecat": [
    "Site_pagecat"
  ],
  "page": "Site_page",
  "ref": "Site_ref",
  "search": "Site_search",
  "mobile": 11,
  "privacypolicy": 12,
  "publisher": {},
  "content": {},
  "keywords": "Site_keywords",
  "kwarray": [
    "Site_kwarray"
  ],
  "inventorypartnerdomain": "Site_inventorypartnerdomain",
  "ext": {
    "partner": {
      "test": "Site",
      "value": 17
    },
    "tags": [
      "one",
      "two"
    ],
    "empty": []
  }
})json";

inline constexpr std::string_view Source = R"json({
  "fd": 1,
  "tid": "Source_tid",
  "pchain": "Source_pchain",
  "schain": {
    "ver": "1.1",
    "complete": 2,
    "nodes": [
      {
        "asi": "SupplyChainNode_asi",
        "sid": "SupplyChainNode_sid"
      }
    ]
  },
  "ext": {
    "partner": {
      "test": "Source",
      "value": 4
    },
    "tags": [
      "one",
      "two"
    ],
    "empty": []
  }
})json";

inline constexpr std::string_view SupplyChain = R"json({
  "ver": "1.1",
  "complete": 2,
  "nodes": [
    {
      "asi": "SupplyChainNode_asi",
      "sid": "SupplyChainNode_sid"
    }
  ],
  "ext": {
    "partner": {
      "test": "SupplyChain",
      "value": 3
    },
    "tags": [
      "one",
      "two"
    ],
    "empty": []
  }
})json";

inline constexpr std::string_view SupplyChainNode = R"json({
  "asi": "SupplyChainNode_asi",
  "sid": "SupplyChainNode_sid",
  "rid": "SupplyChainNode_rid",
  "name": "SupplyChainNode_name",
  "domain": "SupplyChainNode_domain",
  "hp": 6,
  "ext": {
    "partner": {
      "test": "SupplyChainNode",
      "value": 6
    },
    "tags": [
      "one",
      "two"
    ],
    "empty": []
  }
})json";

inline constexpr std::string_view UID = R"json({
  "id": "UID_id",
  "atype": 2,
  "ext": {
    "partner": {
      "test": "UID",
      "value": 2
    },
    "tags": [
      "one",
      "two"
    ],
    "empty": []
  }
})json";

inline constexpr std::string_view User = R"json({
  "id": "User_id",
  "buyeruid": "User_buyeruid",
  "yob": 3,
  "gender": "User_gender",
  "keywords": "User_keywords",
  "kwarray": [
    "User_kwarray"
  ],
  "customdata": "User_customdata",
  "geo": {},
  "data": [
    {}
  ],
  "consent": "User_consent",
  "eids": [
    {}
  ],
  "ext": {
    "partner": {
      "test": "User",
      "value": 11
    },
    "tags": [
      "one",
      "two"
    ],
    "empty": []
  }
})json";

inline constexpr std::string_view UserAgent = R"json({
  "browsers": [
    {
      "brand": "BrandVersion_brand"
    }
  ],
  "platform": {
    "brand": "BrandVersion_brand"
  },
  "mobile": 3,
  "architecture": "UserAgent_architecture",
  "bitness": "UserAgent_bitness",
  "model": "UserAgent_model",
  "source": 7,
  "ext": {
    "partner": {
      "test": "UserAgent",
      "value": 7
    },
    "tags": [
      "one",
      "two"
    ],
    "empty": []
  }
})json";

inline constexpr std::string_view Video = R"json({
  "mimes": [
    "Video_mimes"
  ],
  "minduration": 2,
  "maxduration": 3,
  "startdelay": 4,
  "maxseq": 5,
  "poddur": 6,
  "protocols": [
    7
  ],
  "w": 8,
  "h": 9,
  "podid": "Video_podid",
  "podseq": 11,
  "rqddurs": [
    12
  ],
  "placement": 13,
  "plcmt": 14,
  "linearity": 15,
  "skip": 16,
  "skipmin": 17,
  "skipafter": 18,
  "sequence": 19,
  "slotinpod": 20,
  "mincpmpersec": 20.125,
  "battr": [
    22
  ],
  "maxextended": 23,
  "minbitrate": 24,
  "maxbitrate": 25,
  "boxingallowed": 26,
  "playbackmethod": [
    27
  ],
  "playbackend": 28,
  "delivery": [
    29
  ],
  "pos": 30,
  "companionad": [
    {}
  ],
  "api": [
    32
  ],
  "companiontype": [
    33
  ],
  "poddedupe": [
    34
  ],
  "durfloors": [
    {}
  ],
  "ext": {
    "partner": {
      "test": "Video",
      "value": 35
    },
    "tags": [
      "one",
      "two"
    ],
    "empty": []
  }
})json";

} // namespace adbidable::ortb::tests::fixtures
