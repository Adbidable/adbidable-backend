# Name

BidRequest parsing test endpoint

## Description

Expose `POST /ortb/bid/:hash/request` to verify that bidder can deserialize
OpenRTB JSON into a typed `BidRequest` and serialize it back into JSON.
The response contains the route hash and the parsed request body.

## Solution

- Add a separate `BidRequestHandler`, leaving existing bid and auction routes unchanged.
- Collect HTTP body chunks up to 1 MiB and parse only when the body is complete.
- Use the OpenRTB Boost.JSON wrapper to parse and re-encode the typed request.
- Return HTTP 200 with an object containing `hash` and `body`. Preserve known
  fields and extensions; omit unknown fields according to the existing codec.
- Return HTTP 400 with a JSON error path and message for invalid requests, HTTP
  413 for oversized bodies, and HTTP 500 if re-encoding fails.
- Test nested field conversion and exercise the endpoint against the running bidder.

## Files Affected

| File | Change |
| --- | --- |
| `src/apps/bidder/handlers/BidRequestHandler.cpp`, `src/apps/bidder/handlers/BidRequestHandler.hpp` | Parse and echo typed bid requests with the route hash. |
| `src/apps/bidder/routing.cpp` | Register the dedicated testing endpoint. |
| `cmake/apps_bidder.cmake` | Include the new handler in the bidder executable. |
| `tests/apps/server_test_support.py` | Support HTTP request bodies and chunked transfers. |
| `tests/apps/bidder_routes_test.py` | Test successful round trips, errors, body limits, and existing routes. |
| `tests/ortb/structs/json_test.cpp` | Verify that nested unknown fields are omitted during re-encoding. |
| `README.md` | Describe the endpoint and show a sample request and response. |
| `docs/tasks/00005_bid_request_handler.md` | Document the feature. |
