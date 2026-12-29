# Name

Move application implementations into C++ source files

## Description

Keep application headers focused on declarations. Preserve the single
`handle(response, request)` method, constructor injection, the
`register_routes(app)` entry point and the C++ mock tests. Keep all five
bidder POST paths on the same handler instance.

## Solution

Each application's `dependencies.cpp` creates one injector and returns a
`Handlers` structure with named callbacks. The route table in `routing.cpp`
registers these callbacks through `http::Router`. Copies of a callback share
the injected handler. Boost.DI templates stay in the shared DI helper.

The uWebSockets adapter and the test mocks implement the same request,
response and router interfaces. Each handler has a concrete signature so
its implementation can live in its own source file. Response formatting
and serialization helpers are private to the source file that uses them.

The adapter passes a temporary response wrapper to the initial request
callback and a fresh wrapper to each body callback. The bidder copies the
route hash while the request is valid, keeps the body in the callback and
writes through the response supplied with the current chunk.

## Files Affected

| File | Change |
| --- | --- |
| `src/apps/{bidder,management}/dependencies.{hpp,cpp}` | Declare named callbacks and construct the handlers in source files. |
| `src/apps/{bidder,management}/routing.{hpp,cpp}` | Define route registration for the HTTP interface and uWebSockets in source files. |
| `src/apps/{bidder,management}/handlers/*Handler.{hpp,cpp}` | Move constructors, request handling and response helpers into source files. |
| `src/core/http/http_handler.{hpp,cpp}`, `src/core/http/router.{hpp,cpp}` | Define HTTP interfaces and adapt uWebSockets calls. |
| `src/core/services/UsersService.{hpp,cpp}` | Move construction and repository delegation into the source file. |
| `cmake/apps_{bidder,management}.cmake`, `cmake/core.cmake`, `cmake/tests.cmake` | Build the source files and give the application tests direct access to the DI helper. |
| `tests/mocks/http/Mock{Request,Response,Router}.hpp` | Implement the HTTP interfaces in the mocks. |
| `tests/core/http/{http_handler,router}_test.cpp` | Check callback invocation and uWebSockets registration. |
| `tests/apps/{bidder,management}/routing_test.cpp`, `tests/apps/bidder/handlers/BidRequestHandler_test.cpp` | Check handler selection and response lifetime during body processing. |
| `AGENTS.md`, `README.md`, `CHANGELOG.md`, `CMakeLists.txt` | Document the source layout and record version 0.1.27. |
