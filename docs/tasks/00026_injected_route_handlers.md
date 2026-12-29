# Name

Inject handlers by HTTP action and share the bidder callback across aliases

## Description

Each distinct bidder and management action needs a class with one non-static
`handle(response, request)` method. All dependencies enter through constructors.
Keep the existing URLs and `register_routes(app)` call. Process OpenRTB
requests on all five bidder POST routes.

## Solution

Each application configures its injector in `dependencies.hpp`. Registration
creates one injector. The bidder creates one `BidRequestHandler` callback
and copies it to all five POST paths. Copies retain the same handler after
registration. Each handler's templated method accepts both uWebSockets
pointers and C++ test doubles.

| App | Route | Handler |
| --- | --- | --- |
| Bidder | `GET /health` | `HealthHandler` |
| Bidder | `POST /ortb/bid/:hash/request` | `BidRequestHandler` |
| Bidder | `POST /ortb/bid/:hash` | `BidRequestHandler` |
| Bidder | `POST /ortb/auction/:hash` | `BidRequestHandler` |
| Bidder | `POST /ortb2/bid/:hash` | `BidRequestHandler` |
| Bidder | `POST /ortb2/auction/:hash` | `BidRequestHandler` |
| Management | `GET /health` | `HealthHandler` |
| Management | `GET /api/v1/users` | `UsersHandler` |

Boost.DI supplies `BidRequestService` and `UsersService` to the corresponding
constructors. Management binds `UsersRepository` to `DummyUsersRepository`.
Handlers without dependencies use their default constructors. Each bid
request keeps its own route hash and body. The four former HTTP 204 aliases
now return HTTP 200 with the validated request and hash, HTTP 400 for invalid
input or HTTP 413 above 1 MiB.

## Files Affected

| File | Change |
| --- | --- |
| `src/apps/{bidder,management}/dependencies.{hpp,cpp}`, `routing.hpp` | Move injector configuration into headers, remove the callback factory source files and register every handler through DI. |
| `src/apps/{bidder,management}/handlers/HealthHandler.{hpp,cpp}` | Replace static wrappers with header-only instance handlers. |
| `src/apps/bidder/handlers/BidHandler.{hpp,cpp}`, `tests/apps/bidder/handlers/BidHandler_test.cpp` | Remove the placeholder handler and its test. |
| `src/apps/bidder/handlers/BidRequestHandler.{hpp,cpp}`, `src/apps/management/handlers/UsersHandler.{hpp,cpp}` | Keep one handler method and extract formatting and response functions. |
| `src/core/helpers/di.hpp` | Forward callback arguments to the injected handler. |
| `cmake/apps_{bidder,management}.cmake` | Remove obsolete translation units and expose DI to the routing templates. |
| `tests/apps/{bidder,management}/handlers/*_test.cpp` | Exercise each handler through `handle`. |
| `tests/apps/bidder/main_test.cpp` | Exercise valid, chunked, malformed and oversized requests on all five POST routes. |
| `tests/mocks/http/MockRouter.hpp`, `tests/apps/{bidder,management}/routing_test.cpp` | Match the handler type for each HTTP method and path. |
| `AGENTS.md`, `README.md`, `CHANGELOG.md`, `CMakeLists.txt` | Record the handler convention and version 0.1.26. |
