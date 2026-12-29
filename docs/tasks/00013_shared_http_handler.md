# Name

Shared HTTP handler signature

## Description

Declare the bidder's three static callbacks with a single function type.
Preserve existing route registration and handler implementations.

## Solution

Use `core::http::HttpHandler` for the non-TLS uWebSockets callback signature.
Each class declares `static core::http::HttpHandler handle;`. The compiler
checks each definition against the shared declaration.

Compile the GET and POST registration check with the bidder, where the
uWebSockets headers are already available. The check runs at compile time
and registers no routes. The management application keeps its Drogon callback.

## Files Affected

| File | Change |
| --- | --- |
| `src/core/http/http_handler.hpp` | Define the function type alias. |
| `src/core/http/http_handler.cpp` | Check compatibility with GET and POST registration. |
| `cmake/apps_bidder.cmake` | Compile the check with the bidder target. |
| `src/apps/bidder/handlers/BidHandler.hpp` | Use the alias for bid and auction routes. |
| `src/apps/bidder/handlers/BidRequestHandler.hpp` | Use the alias for the request validation route. |
| `src/apps/bidder/handlers/HealthHandler.hpp` | Use the alias for the health route. |
| `docs/tasks/00013_shared_http_handler.md` | Document the shared callback signature. |
