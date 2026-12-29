# Name

Public JSON document serialization

## Description

Centralize JSON serialization in the OpenRTB JSON wrapper, including the custom
response object returned by the bidder's BidRequest testing endpoint.

## Solution

- Expose the existing `ortb::json::serialize_document()` method to serialize
  generic Boost.JSON values without requiring a typed OpenRTB structure.
- Reuse the same method for typed OpenRTB serialization and HTTP responses.
- Verify generic document serialization with unit tests and retain the existing
  BidRequest endpoint integration tests to ensure responses remain unchanged.

## Files Affected

| File | Change |
| --- | --- |
| `src/ortb/json.hpp` | Declare the public method and reuse it in typed serialization. |
| `src/ortb/json/document.cpp` | Expose the document serializer outside the internal namespace. |
| `src/apps/bidder/handlers/BidRequestHandler.cpp` | Serialize all JSON responses through the wrapper. |
| `tests/ortb/structs/json_test.cpp` | Test generic JSON document serialization. |
| `docs/tasks/00006_json_document_serialization.md` | Document the change. |
