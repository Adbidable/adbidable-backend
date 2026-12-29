# Name

Share JSON and dependency injection helpers

## Description

Centralize Boost.JSON and Boost.DI usage under `src/core/helpers/`. Keep
OpenRTB model validation in the codec and application bindings in each app.

## Solution

`adbidable::core::helpers::json` exposes `Value`, `Object`, `Array`, `Error`
and `Result<T>`. Its parser returns a value or a path and message through
`std::expected`. It keeps the last duplicate key, parses numbers precisely,
limits nesting to 1,000 levels and rejects non-finite numbers throughout the
document. Serialization returns a string.

The typed OpenRTB API uses these types and delegates document parsing and
serialization to the helper. Existing calls to `ortb::json::serialize_document`
remain valid. Field validation, extension object checks and model conversion
stay in the OpenRTB codec.

`adbidable::core::helpers::di` exposes `make_injector` and
`bind<Interface, Implementation>()`. Each application chooses its bindings
at startup. Separate CMake targets keep Boost.DI out of the JSON helper.

The bidder's existing chained response calls require pointers. The handlers
and their mocks now pass pointers consistently. Body callbacks keep a copy
of the response pointer and the route hash.

## Files Affected

| File | Change |
| --- | --- |
| `src/core/helpers/json.{hpp,cpp}`, `src/ortb/json/document.cpp` | Move document parsing and serialization into core. |
| `src/core/helpers/di.hpp`, `src/apps/{bidder,management}/dependencies.cpp` | Expose injector creation and binding through a shared header. |
| `src/ortb/json.hpp`, `src/ortb/json/{decode,encode}.cpp`, `src/ortb/structs/*.hpp` | Use the shared JSON types and retain the typed codec API. |
| `src/core/services/BidRequestService.cpp`, `src/apps/management/handlers/UsersHandler.cpp` | Serialize the bid request envelope and the users array with the helper. |
| `src/apps/bidder/handlers/{BidHandler,BidRequestHandler}.{hpp,cpp}` | Use the helper for JSON errors and pass pointers to chained response calls. |
| `cmake/{core,ortb,apps,apps_bidder,apps_management,tests}.cmake` | Link helper targets to the libraries, applications and tests that use them. |
| `tests/core/helpers/{json,di}_test.cpp` | Cover document handling, parser limits and constructor injection. |
| `tests/ortb/json_test.cpp`, `tests/ortb/json/{document,encode,decode}_test.cpp` | Move the former document tests to the facade suite and use shared types. |
| `tests/core/services/BidRequestService_test.cpp`, `tests/support/{HttpClient.cpp,ortb/json.hpp}` | Use the shared parser for service, HTTP and round-trip checks. |
| `tests/apps/{bidder,management}/{main,dependencies}_test.cpp`, `tests/apps/bidder/handlers/{BidHandler,BidRequestHandler}_test.cpp`, `tests/apps/management/handlers/UsersHandler_test.cpp` | Verify application behavior with the helpers and pointer callbacks. |
| `README.md`, `docs/tasks/00022_json_di_helpers.md` | Document the helper APIs and migration. |
| `CMakeLists.txt`, `CHANGELOG.md` | Record version 0.1.22. |
