# Changelog

## Unreleased

## 0.1.28 (2026-12-29)

### Changed

- Moved task documents to `docs/tasks/` and updated the README, changelog
  and task numbering rules to use the new directory.
  [Task 00028](docs/tasks/00028_task_directory.md)

## 0.1.27 (2026-12-29)

### Changed

- Moved route registration, DI configuration, handler methods and `UsersService`
  into `.cpp` files. Application headers now contain declarations only.
- Added HTTP adapters so uWebSockets and C++ mocks use the same handler
  signatures. During chunked uploads, the bidder writes through the response
  supplied with the current chunk.
  [Task 00027](docs/tasks/00027_application_implementations.md)

## 0.1.26 (2026-12-29)

### Changed

- **Breaking change** for POST requests to `/ortb/bid/:hash`,
  `/ortb/auction/:hash`, `/ortb2/bid/:hash` and `/ortb2/auction/:hash`.
  These paths previously returned HTTP 204. They now use the same
  `BidRequestHandler` as `/ortb/bid/:hash/request`. Valid requests return
  HTTP 200 with the route hash and validated OpenRTB body as JSON. Invalid
  requests return HTTP 400 and bodies larger than 1 MiB return HTTP 413.
- Both apps construct handlers through DI. Each handler has a single
  `handle(response, request)` method.
  [Task 00026](docs/tasks/00026_injected_route_handlers.md)

## 0.1.25 (2026-12-29)

### Changed

- Bidder and management now use `register_routes(app)`. Each application
  creates its service-backed callbacks through dependency injection during
  registration. HTTP paths and responses are unchanged.
  [Task 00025](docs/tasks/00025_route_callbacks.md)

## 0.1.24 (2026-12-29)

### Removed

- Removed the Python Makefile dry-run tests. Local builds and the C++ test
  suite no longer require Python. CI still uses Python to install CMake.
  [Task 00024](docs/tasks/00024_remove_makefile_tests.md)

## 0.1.23 (2026-12-29)

### Removed

- Removed `make watch`, `watch_bidder`, `watch_management`, `watch_structs` and
  `watch_test`, along with the Python watcher and its tests. Use `make test`
  or the individual `check_*` targets to run checks on demand.
  [Task 00023](docs/tasks/00023_remove_watch_mode.md)

## 0.1.22 (2026-12-29)

### Added

- `core/helpers/json.hpp` provides JSON value types, `parse` and `serialize`.
  Parsing returns `std::expected` with a path and message on failure.
- `core/helpers/di.hpp` exposes `make_injector` and
  `bind<Interface, Implementation>()` for application startup.
  [Task 00022](docs/tasks/00022_json_di_helpers.md)

### Changed

- Management and bidder use the shared helpers. The OpenRTB codec keeps
  its typed API, validation rules and last-value-wins duplicate key handling.
- Bidder handlers now pass uWebSockets pointers directly. The request body
  callback captures the response pointer by value.

## 0.1.21 (2026-12-28)

### Added

- Management serves a JSON array of two synthetic users at `GET /api/v1/users`.
  The endpoint uses a dummy repository and requires no authentication.
  [Task 00021](docs/tasks/00021_application_dependency_injection.md)

### Changed

- Both applications use Boost.DI at startup. Services and repositories live
  in `core`. The bidder delegates OpenRTB processing to `BidRequestService`.
- Task filenames and links use five-digit numbers. The
  [README task index](README.md#task-index) groups them by topic.

## 0.1.20 (2026-12-28)

### Changed

- Both health handlers now pass the uWebSockets response pointer directly
  to `respond`. The `GET /health` response is unchanged.
  [Task 00020](docs/tasks/00020_health_response_pointers.md)

## 0.1.19 (2026-12-28)

### Changed

- Disabled unused WebSocket compression and removed the zlib requirement
  from both applications and CI. [Task 00019](docs/tasks/00019_http_dependencies.md)

## 0.1.18 (2026-12-28)

### Changed

- Management now uses the same uWebSockets stack as the bidder. It retains
  `MANAGEMENT_PORT` and `GET /health` and rejects an occupied port at startup.
  The build no longer requires Drogon or Trantor.
  [Task 00018](docs/tasks/00018_management_uwebsockets.md)

## 0.1.17 (2026-12-28)

### Changed

- Place template parameter lists on a separate line above declarations.
  [Task 00017](docs/tasks/00017_template_declaration_formatting.md)

## 0.1.16 (2026-12-28)

### Changed

- Tests mirror the source tree. CMake checks each source has a matching
  test when testing is enabled. Both applications now use C++ for route,
  handler and live HTTP checks. [Task 00016](docs/tasks/00016_mirror_test_structure.md)

## 0.1.15 (2026-12-28)

### Changed

- The OpenRTB parser now uses the last occurrence of a duplicate JSON key,
  including keys in nested extension objects. Earlier versions rejected the
  entire document. The bidder validates the retained value and returns HTTP
  400 with a field path if it is invalid. [Task 00009](docs/tasks/00009_simplify_ortb_json.md)
- The JSON codec uses Boost.PFR to map all 38 OpenRTB models by member name.
  Builds require Boost.PFR headers alongside Boost.JSON. The codec still
  rejects numeric overflow and preserves explicit zero values and empty arrays.
- C++ continuations use two spaces.
  [Task 00010](docs/tasks/00010_continuation_indentation.md)
- JSON object initializers place one field per line with a trailing comma.
  [Task 00011](docs/tasks/00011_json_initializer_formatting.md)

### Added

- `json::Result<T>` aliases `std::expected<T, json::Error>`. Callers can chain
  conversions with `and_then` and `transform` while retaining validation errors.
- Shared HTTP status constants preserve existing codes and reason phrases.
  [Task 00012](docs/tasks/00012_http_status_codes.md)
- Bidder handlers share a common uWebSockets callback signature.
  [Task 00013](docs/tasks/00013_shared_http_handler.md)
- CMake consumers can link `adbidable::core::http` to get the handler header
  and its uWebSockets dependencies. The bidder watcher includes HTTP sources
  and tests. [Task 00014](docs/tasks/00014_core_http_cmake.md)
- Starting with this release, the patch version is the highest task number
  without leading zeros. [Task 00015](docs/tasks/00015_task_based_versioning.md)

## 0.0.1

### Added

- A single CMake entry point builds the C++26 management and bidder
  applications. Both expose health checks.
  [Task 00001](docs/tasks/00001_cmake_consolidation.md)
- GoogleTest unit tests, HTTP integration tests, Make targets for testing
  and formatting, and GitHub Actions checks.
- Watch commands rebuild and test affected components when files change.
  [Task 00002](docs/tasks/00002_watch_tasks.md)
- `MANAGEMENT_PORT` and `BIDDER_PORT` configure each server independently.
  [Task 00003](docs/tasks/00003_app_ports.md)
- Shared user and role types, permission helpers and stream output for `User`.
- Typed OpenRTB 2.6 request and response models.
  [Task 00004](docs/tasks/00004_openrtb_structures.md)
- A bidder endpoint validates and echoes OpenRTB requests.
  [Task 00005](docs/tasks/00005_bid_request_handler.md)
- `ortb::json::serialize_document` serializes generic JSON documents.
  [Task 00006](docs/tasks/00006_json_document_serialization.md)
- `ortb::json::Value` exposes the JSON value type to callers.
  [Task 00007](docs/tasks/00007_json_value_alias.md)
- Separate Make targets run development builds and produce optimized binaries.
  [Task 00008](docs/tasks/00008_app_build_optimization.md)
