# Adbidable

Adbidable is a C++26 project built with CMake. It contains management and bidder
applications built on uWebSockets, shared core helpers, OpenRTB models, and
C++ unit and HTTP integration tests.

See the [changelog](CHANGELOG.md) for release history or browse the
[task index](#task-index) by topic.

## Requirements

- CMake 4.2 or newer
- A C++26-compatible compiler
- GNU Make
- Boost 1.90 or newer with Boost.JSON, Boost.PFR and Boost.Beast (`brew install boost` on macOS; `libboost-json-dev` on Debian/Ubuntu)
- `clang-format` (for formatting)

CMake fetches uWebSockets, uSockets and the header-only Boost.DI library.
Both applications serve HTTP with WebSocket compression disabled, so they
do not require zlib.

## Build

Build all applications:

```sh
make apps
```

The executables are written to `build/bin/`:

- `adbidable_management`
- `adbidable_bidder`

Build an individual app with `make build_management` or `make build_bidder`.

Build and run an individual application:

```sh
make run_management
make run_bidder
```

Build optimized release binaries (`-O3` with GCC and Clang), without running them:

```sh
make release_management
make release_bidder
```

Release executables are written to `build/release/bin/`, separate from the normal
builds. `RELEASE_BUILD_DIR` can override the release build directory.

The management and bidder HTTP servers both listen on port 8080 by default.
Override their ports using `MANAGEMENT_PORT` and `BIDDER_PORT`, respectively:

```sh
MANAGEMENT_PORT=8081 make run_management
BIDDER_PORT=8082 make run_bidder
```

Use different ports to run the applications simultaneously. Management binds
to `0.0.0.0` and exits with an error if its port is already in use. Both apps
accept ports from 1 to 65535 and expose `GET /health` with JSON status `ok`.

## Management users

With management running on port 8081, request the sample user list.

```sh
curl http://localhost:8081/api/v1/users
```

`GET /api/v1/users` returns HTTP 200 and a JSON array with two synthetic
users. Each entry contains `id`, `email`, `first_name`, `last_name`, `role`,
`active` and `deleted`. The endpoint has no authentication or database.

## Route handlers

Both applications call `register_routes(app)` at startup. The five bidder
POST paths share one `BidRequestHandler`. Each handler class has a single
`handle(response, request)` method. The app injector constructs every handler.
Handlers receive services through their constructors. Each handler header
declares the class and its matching `.cpp` file implements the methods.

The HTTP interfaces in `src/core/http/` support uWebSockets and the test mocks.
Request and response pointers are valid only during the callback that supplies
them. Copy request parameters needed later and use the response passed to
each body chunk callback.

Services live in `src/core/services/` and repositories in `src/core/repositories/`.
Management's `dependencies.cpp` uses the DI helper to bind `UsersRepository` to
`DummyUsersRepository`. The `UsersHandler` calls `UsersService::list()` and
serializes the returned users. The bidder injects `BidRequestService` into
`BidRequestHandler` for OpenRTB processing.

## Core helpers

Use `core/helpers/json.hpp` for JSON documents. Parsing returns
`std::expected<Value, Error>` with a path and message on failure. Serialization
returns a string. The helper also exposes `Object` and `Array`.

```cpp
namespace json = adbidable::core::helpers::json;

auto document = json::parse(R"({"status":"ok"})");
auto text = document.transform(json::serialize);
```

Each application's `dependencies.cpp` uses `core/helpers/di.hpp` to build
callbacks in `make_handlers()`. Each call to `di::make_callback` creates a
handler. Copies of the callback share that handler after the injector goes
out of scope. Register these callbacks in `routing.cpp`.

```cpp
const auto handlers = make_handlers();
router.get("/health", handlers.health_handler);
router.get("/api/v1/users", handlers.users_handler);
```

## OpenRTB models

`src/ortb/structs/` contains the 38 request and response objects from IAB
[OpenRTB 2.6-202611](https://github.com/InteractiveAdvertisingBureau/openrtb2.x/blob/2.6-202611/2.6.md).
The `adbidable::ortb` library parses documents with the core JSON helper and uses
Boost.PFR to map aggregate member names directly to JSON keys. When a key
appears more than once, the last value wins before OpenRTB validation.

The bidder accepts an OpenRTB BidRequest as JSON on any of these POST paths.

- `/ortb/bid/:hash/request`
- `/ortb/bid/:hash`
- `/ortb/auction/:hash`
- `/ortb2/bid/:hash`
- `/ortb2/auction/:hash`

```sh
curl -X POST http://localhost:8080/ortb/bid/test-hash/request \
  -H 'Content-Type: application/json' \
  -d '{"id":"auction-1","imp":[{"id":"slot-1"}]}'
```

The HTTP 200 response contains the route hash and the re-serialized BidRequest.

```json
{"hash":"test-hash","body":{"id":"auction-1","imp":[{"id":"slot-1"}]}}
```

Invalid requests return HTTP 400 with `path` and `message`. Bodies larger than
1 MiB return HTTP 413. All five routes validate and echo requests for testing.
They do not run auctions.

```cpp
#include "ortb/json.hpp"
#include "ortb/structs/BidRequest.hpp"

using namespace adbidable::ortb;

auto request = json::parse<structs::BidRequest>(
    R"({"id":"auction-1","imp":[{"id":"slot-1"}]})");
auto payload = request.and_then(json::serialize<structs::BidRequest>);
auto domain = request.transform([](const auto& bid) {
  return bid.site.and_then([](const auto& site) { return site.domain; });
});
```

`json::Result<T>` aliases `std::expected<T, json::Error>`. Here `domain` holds
a validation error, an empty `std::optional<std::string>` for an omitted site
or domain, or the supplied domain name.

Optional fields retain their presence or absence, including explicitly empty
arrays and zero values. Documented protocol defaults apply when omitted.
Unknown fields are ignored for forward compatibility, and `ext` objects are
preserved. Validation errors report the JSON field path.

## Test

```sh
make test
```

CMake fetches GoogleTest and GoogleMock. Each source basename has a matching
C++ test in the same relative directory under `tests/`. For example,
`src/apps/management/handlers/UsersHandler.cpp` and its header share
`tests/apps/management/handlers/UsersHandler_test.cpp`. CMake checks matching paths
and capitalization when tests are enabled.

- `tests/mocks/` provides routers and HTTP request and response doubles.
- `tests/support/` holds shared fixtures, the Boost.Beast client and the POSIX
  process helper. The application tests launch the real binaries for startup,
  port configuration and HTTP checks. Port 8080 must be free for default-port tests.
- `tests/build/` contains the C++26 standard check.

To build and test a single area, run `make check_bidder`,
`make check_management` or `make check_structs`. Each command runs once.

After building with `make test`, run selected tests with CTest.

```sh
# Router tests use injected mocks and need no listening port.
ctest --test-dir build -R RoutingTest --output-on-failure

# Both default-port health checks launch the actual applications.
ctest --test-dir build -R DefaultPortHealthcheck --output-on-failure
```

## Format

Format project C++ source and header files:

```sh
make format
```

Check formatting without modifying files:

```sh
make format-check
```

Formatting rules are defined in `.clang-format`.

## Task index

The [task documents](docs/tasks/) use five-digit numbers. Starting with version
`0.1.15`, the patch number is the highest task number without leading zeros.
For example, task `00028` corresponds to version `0.1.28`.

| Topic | Tasks |
| --- | --- |
| Build and release | [00001 CMake modules](docs/tasks/00001_cmake_consolidation.md) · [00008 Run and release targets](docs/tasks/00008_app_build_optimization.md) · [00015 Versioning](docs/tasks/00015_task_based_versioning.md) |
| Development and tests | [00002 Original watch commands](docs/tasks/00002_watch_tasks.md) · [00016 Mirrored C++ tests](docs/tasks/00016_mirror_test_structure.md) · [00023 Remove watch mode](docs/tasks/00023_remove_watch_mode.md) · [00024 Remove Python Makefile tests](docs/tasks/00024_remove_makefile_tests.md) · [00028 Task directory](docs/tasks/00028_task_directory.md) |
| Application servers | [00003 Ports](docs/tasks/00003_app_ports.md) · [00018 Management on uWebSockets](docs/tasks/00018_management_uwebsockets.md) · [00019 HTTP dependencies](docs/tasks/00019_http_dependencies.md) · [00027 Application implementations](docs/tasks/00027_application_implementations.md) |
| OpenRTB | [00004 Models](docs/tasks/00004_openrtb_structures.md) · [00005 Bid request endpoint](docs/tasks/00005_bid_request_handler.md) · [00009 JSON conversion](docs/tasks/00009_simplify_ortb_json.md) |
| JSON documents | [00006 Serialization](docs/tasks/00006_json_document_serialization.md) · [00007 Value type](docs/tasks/00007_json_value_alias.md) |
| C++ formatting | [00010 Continuation indentation](docs/tasks/00010_continuation_indentation.md) · [00011 JSON initializers](docs/tasks/00011_json_initializer_formatting.md) · [00017 Template declarations](docs/tasks/00017_template_declaration_formatting.md) |
| HTTP handlers | [00012 Status codes](docs/tasks/00012_http_status_codes.md) · [00013 Callback signature](docs/tasks/00013_shared_http_handler.md) · [00014 Core HTTP target](docs/tasks/00014_core_http_cmake.md) · [00020 Health response pointers](docs/tasks/00020_health_response_pointers.md) · [00026 Injected route handlers](docs/tasks/00026_injected_route_handlers.md) |
| Services and helpers | [00021 Dependency injection and users](docs/tasks/00021_application_dependency_injection.md) · [00022 JSON and DI helpers](docs/tasks/00022_json_di_helpers.md) · [00025 Route callbacks](docs/tasks/00025_route_callbacks.md) |

## License

This is a private, proprietary project. See [LICENSE](LICENSE) for terms.
