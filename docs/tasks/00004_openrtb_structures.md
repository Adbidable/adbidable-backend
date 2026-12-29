# Name

OpenRTB 2.6 structures and core reorganization

## Description

Introduce typed request and response data models for the bidding protocol and
move existing domain structures and helpers into the `core` component.

## Solution

- Implement all 38 request and response objects and their 417 named fields
  documented in IAB Tech Lab's [OpenRTB 2.6-202611 specification](https://github.com/InteractiveAdvertisingBureau/openrtb2.x/blob/2.6-202611/2.6.md),
  including the November 2026 SupplyChain 1.1 revision.
- Use C++26 aggregates, `std::optional` for optional attributes, vectors for
  arrays, signed 64-bit integers, doubles for JSON numeric fields documented as
  floats, and Boost.JSON values for `ext`. Optional values are not materialized
  when omitted; the specification's defaults are identified in the models.
- Provide `parse<T>`, `from_json<T>`, `to_json`, and `serialize` in the
  `adbidable::ortb::json` namespace with structured errors containing a JSON
  path. Validate object types, required values, and relevant conditional
  requirements. Unknown fields and new enumeration values remain tolerated;
  extension contents are preserved.
- Use Boost.JSON 1.90 or newer for parsing, serialization and scalar conversions, with a
  strict Boost parser handler to reject duplicate JSON object keys.
  [Task 00009](00009_simplify_ortb_json.md) supersedes this duplicate-key policy.
- Group JSON decoding, encoding, document input/output and validation in
  `src/ortb/json/`, retaining `src/ortb/json.hpp` as the public API.
- Keep the Native Ads request and creative markup string-valued as specified
  by OpenRTB; Native Ads payloads and bidding decisions are separate concerns.
- Move core structures and helpers into `src/core` and their tests into
  `tests/core`, updating namespaces, includes, library targets, and watchers.
- Consolidate core library definitions in `cmake/core.cmake`, add a dedicated
  `cmake/ortb.cmake`, and preserve the existing Makefile commands and HTTP routes.
- Exercise all object types through JSON round trips, verify validation errors,
  and test bid request/response interoperability.

Schema attribution: IAB Tech Lab, OpenRTB 2.6-202611, distributed under
[CC BY 3.0](https://creativecommons.org/licenses/by/3.0/). The C++ models and
codec are project implementations of the documented schema.

## Files Affected

| File or directory | Change |
| --- | --- |
| `src/core/structs/`, `src/core/helpers/` | Relocated core structures and environment/role helpers. |
| `src/ortb/structs/`, `src/ortb/structs.hpp` | Typed OpenRTB object models and aggregate include. |
| `src/ortb/json/`, `src/ortb/json.hpp` | Grouped Boost.JSON codec, strict parser, validation and shared schema mapping. |
| `src/apps/management/main.cpp`, `src/apps/bidder/main.cpp` | Update core helper references. |
| `CMakeLists.txt`, `cmake/core.cmake`, `cmake/ortb.cmake` | Core and OpenRTB build configuration. |
| `cmake/structs.cmake`, `cmake/helpers.cmake` | Removed after consolidation into `cmake/core.cmake`. |
| `cmake/apps_bidder.cmake`, `cmake/apps_management.cmake`, `cmake/tests.cmake` | Update dependencies and test targets. |
| `Makefile`, `scripts/watch.py` | Keep build and watch targets consistent with the new layout. |
| `tests/core/`, `tests/ortb/`, `tests/watch/test_watcher.py` | Relocated and expanded test coverage. |
| `README.md`, `docs/tasks/00003_app_ports.md` | Document usage and update core path references. |
| `.github/workflows/ci.yml` | Install Boost.JSON for CI builds. |
| `docs/tasks/00004_openrtb_structures.md` | Documents the feature. |
