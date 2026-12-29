# Name

Simplify OpenRTB JSON conversion

## Description

Use Boost's standard parser and keep the last value for duplicate keys.
Reduce repeated mapping code and compose conversions with standard C++ types
while preserving OpenRTB validation and error paths.

## Solution

- Parse the complete document with Boost.JSON at the existing depth limit of
  1,000 and precise number settings. Check the resulting tree for non-finite
  numbers, including values inside extensions and unknown fields.
- Visit aggregate members by name with Boost.PFR in both directions. All 417
  member names match the wire keys. Renaming a member now changes the wire
  format, so keep the independent round-trip fixtures aligned with OpenRTB.
- Instantiate both conversions from one list of 38 model types. Keep strict
  integer checks, validate required fields and skip building error paths for
  missing optional members.
- Use `json::Result<T>` for `std::expected<T, json::Error>` and retain
  `std::optional<T>` for optional attributes. Compose fallible operations
  with `and_then` and map successful values with `transform`.
- Check duplicate names, overflow, optional values and validation errors
  through GoogleTest and the running bidder's request endpoint.

## Files Affected

| File | Change |
| --- | --- |
| `src/ortb/json.hpp` | Define the result alias and compose parsing and serialization. |
| `src/ortb/json/document.cpp` | Parse with Boost.JSON and check numeric overflow. |
| `src/ortb/json/strict_parser.hpp` | Remove the custom event handler. |
| `src/ortb/json/fields.hpp` | Remove the manual field table. |
| `src/ortb/json/common.hpp` | Visit aggregate fields by name with Boost.PFR. |
| `src/ortb/json/models.inc` | Share the list of explicitly instantiated models. |
| `src/ortb/json/decode.cpp`, `src/ortb/json/encode.cpp` | Convert reflected members and propagate errors. |
| `src/ortb/json/errors.hpp` | Accept field names as string views. |
| `src/ortb/json/validation.cpp` | Use the result alias for conditional rules. |
| `tests/ortb/structs/json_test.cpp` | Cover duplicate keys, overflow and composition with optional values. |
| `tests/apps/bidder_routes_test.py` | Verify final values and HTTP 400 responses. |
| `README.md`, `docs/tasks/00004_openrtb_structures.md` | Explain the API and flag the superseded duplicate policy. |
| `docs/tasks/00009_simplify_ortb_json.md` | Record the design and verification approach. |
