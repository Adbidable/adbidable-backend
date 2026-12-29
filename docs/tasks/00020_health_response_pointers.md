# Name

Use response pointers in both health handlers

## Description

Keep the same member access syntax throughout each health response chain
while preserving the HTTP status, content type and JSON body.

## Solution

Forward the uWebSockets response pointer directly to `respond(auto* response)`.
Since `writeHeader` returns a pointer, both calls in the chain use `->`.
Unit tests pass the address of a local mock. The existing HTTP tests check
`GET /health` on both running applications.

## Files Affected

| File | Change |
| --- | --- |
| `src/apps/{bidder,management}/handlers/HealthHandler.cpp` | Forward the response pointer. |
| `src/apps/{bidder,management}/handlers/HealthHandler.hpp` | Accept a pointer and use arrow syntax throughout the chain. |
| `tests/apps/{bidder,management}/handlers/HealthHandler_test.cpp` | Pass mock pointers and check the response status, headers and body. |
| `CMakeLists.txt`, `CHANGELOG.md` | Record version 0.1.20. |
| `docs/tasks/00020_health_response_pointers.md` | Document the change. |
