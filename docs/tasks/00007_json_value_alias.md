# Name

Public OpenRTB JSON value type

## Description

Keep the bidder's request handler independent of direct Boost.JSON includes and
namespace references when constructing and serializing JSON responses.

## Solution

- Expose `ortb::json::Value` as an alias for `boost::json::value` and use it in
  the public conversion and serialization API. The alias adds no runtime cost.
- Use the alias and `ortb::json::serialize_document()` in the bidder handler.
- Verify that typed request conversion, generic JSON response serialization,
  and the existing HTTP integration tests continue to work unchanged.

## Files Affected

| File | Change |
| --- | --- |
| `src/ortb/json.hpp` | Expose `Value` and use it in the JSON API. |
| `src/ortb/json/document.cpp` | Use the alias in document conversion functions. |
| `src/apps/bidder/handlers/BidRequestHandler.cpp` | Remove direct Boost.JSON usage. |
| `tests/ortb/structs/json_test.cpp` | Exercise the alias with typed and generic JSON conversions. |
| `docs/tasks/00007_json_value_alias.md` | Document the change. |
