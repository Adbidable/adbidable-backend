# Name

Core HTTP build dependencies and bidder namespace alias

## Description

Allow a consumer of `adbidable::core::http` to include the public handler
header and register uWebSockets callbacks without providing its own include
paths or library list. Shorten bidder handler declarations and status references.

## Solution

Expose uWebSockets headers, uSockets, thread support, zlib and the non-TLS
configuration through the `adbidable::uwebsockets` interface target.
Link it publicly from `adbidable::core::http`. The core HTTP library now
compiles the handler compatibility check introduced in
[task 00013](00013_shared_http_handler.md). Management keeps its Drogon dependencies.

Declare `namespace http = adbidable::core::http;` inside the bidder namespace
in each standalone handler header. Use `http::HttpHandler` for declarations
and `http::status::NoContent` and the other named constants in responses.

The HTTP test executable links only the core HTTP library and GoogleTest.
It registers a callback for both GET and POST. The existing bidder integration
tests check live responses.

## Files Affected

| File | Change |
| --- | --- |
| `cmake/uwebsockets.cmake` | Define the reusable interface and its uSockets dependency. |
| `cmake/core.cmake` | Compile the handler check and publish the HTTP dependencies. |
| `cmake/apps_bidder.cmake` | Consume the core HTTP target and remove duplicate dependency setup. |
| `cmake/tests.cmake` | Register the handler consumer test in the HTTP test target. |
| `src/apps/bidder/handlers/BidHandler.hpp`, `src/apps/bidder/handlers/BidRequestHandler.hpp`, `src/apps/bidder/handlers/HealthHandler.hpp` | Alias the core HTTP namespace and simplify handler declarations. |
| `src/apps/bidder/handlers/BidHandler.cpp`, `src/apps/bidder/handlers/BidRequestHandler.cpp` | Refer to status constants through the alias. |
| `tests/core/http/http_handler_test.cpp` | Compile, link and register handlers as a consumer. |
| `docs/tasks/00014_core_http_cmake.md` | Document the updated target dependencies and alias. |
