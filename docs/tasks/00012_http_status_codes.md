# Name

Shared HTTP status codes

## Description

Replace repeated status text in the bidder with named constants that include
the numeric code and reason phrase expected by uWebSockets.

## Solution

Declare immutable string views in `adbidable::core::http::status` and define
them in one translation unit with `constinit`. This avoids dynamic initialization
and per-request formatting. The values are available at runtime to callers.

Group the constants by response class using the
[IANA HTTP status code registry](https://www.iana.org/assignments/http-status-codes/http-status-codes.xhtml).
Exclude temporary, unused, unassigned and obsoleted entries. Preserve the
bidder's existing `413 Payload Too Large` reason phrase for compatibility.

## Files Affected

| File | Change |
| --- | --- |
| `src/core/http/status_codes.hpp`, `src/core/http/status_codes.cpp` | Declare and define the status strings. |
| `src/apps/bidder/handlers/BidHandler.cpp`, `src/apps/bidder/handlers/BidRequestHandler.cpp` | Use named statuses for all explicit responses. |
| `cmake/core.cmake`, `cmake/apps_bidder.cmake` | Build and link the core HTTP library. |
| `cmake/tests.cmake`, `Makefile` | Register HTTP unit tests and run them in full and bidder checks. |
| `tests/core/http/status_codes_test.cpp` | Check status text across all five classes. |
| `tests/apps/bidder_routes_test.py` | Verify reason phrases on live HTTP responses. |
| `scripts/watch.py`, `tests/watch/test_watcher.py` | Include HTTP sources and tests in bidder watch coverage. |
| `docs/tasks/00012_http_status_codes.md` | Document the change. |
