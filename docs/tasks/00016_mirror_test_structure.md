# Name

Mirror the source tree in C++ tests

## Description

Make tests easy to find by source path, allow route and handler tests to
inject dependencies, and preserve HTTP coverage against running applications.

## Solution

Each distinct source basename has a case-sensitive `_test.cpp` counterpart.
Matching headers and implementations share one file. This gives 61 mirrored
test files for 72 source files, including all 38 OpenRTB model headers.
CMake checks for missing and unmatched files when testing is enabled.

Both routers accept an injected object. Their implementation files instantiate
the templates for uWebSockets and Drogon. The application binaries and test
executables link the same route libraries. The bidder's static callbacks
delegate to functions that accept a response or a request and response pair.
Management's health handler uses its existing callback for assertions.

GoogleMock verifies HTTP methods, paths and handler identities. Unit tests
exercise body chunks, request parameter lifetime, aborts, size limits and
error responses. C++ integration tests use POSIX child processes and Boost.Beast
to exercise real HTTP routes, custom and invalid ports, and health checks.
CTest serializes the application tests to protect port 8080. The Python tests
for the watcher and Makefile remain separate.

## Files Affected

| File or directory | Change |
| --- | --- |
| `src/apps/{bidder,management}/routing.{hpp,cpp}` | Share registration logic between real and mock routers. |
| `src/apps/bidder/handlers/{BidHandler,BidRequestHandler,HealthHandler}.{hpp,cpp}` | Keep callback signatures and inject dependencies for handler assertions. |
| `src/apps/management/handlers/HealthHandler.hpp` | Group standard and framework includes. |
| `tests/apps/{bidder,management}/` | Add mirrored C++ route, handler and application tests. |
| `tests/apps/{bidder_routes_test,healthcheck_test,port_config_test,server_test_support}.py` | Replace Python HTTP checks with C++ coverage. |
| `tests/mocks/{http,management}/` | Add mock routers, request and response support. |
| `tests/support/{HttpClient,ServerProcess}.{hpp,cpp}` | Send HTTP requests, launch applications and clean up children. |
| `tests/core/structs/{User,UserRole}_test.cpp`, `tests/core/helpers/role_test.cpp` | Split the former `user_test.cpp` by responsibility. |
| `tests/ortb/structs/`, `tests/ortb/structs_test.cpp`, `tests/ortb/json/`, `tests/ortb/json_test.cpp` | Split the former `tests/ortb/structs/json_test.cpp` into individual model, facade and codec checks. |
| `tests/support/ortb/{fixtures,json}.hpp` | Move model fixtures and share conversion assertions. |
| `tests/build/cpp_standard_test.cpp`, `cmake/core.cmake` | Move the compiler check from the test root and update its paths. |
| `cmake/apps_bidder.cmake`, `cmake/apps_management.cmake`, `cmake/tests.cmake`, `Makefile` | Build reusable routes, validate test paths, discover tests and wire scoped checks. |
| `scripts/watch.py`, `tests/watch/test_watcher.py` | Watch mirrored tests, mocks and support files and verify affected scopes. |
| `AGENTS.md`, `README.md`, `docs/tasks/00016_mirror_test_structure.md` | Document the convention and test commands. |
| `CMakeLists.txt`, `CHANGELOG.md` | Record version 0.1.16. |
