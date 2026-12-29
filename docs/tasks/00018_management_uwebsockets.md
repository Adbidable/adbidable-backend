# Name

Migrate management to uWebSockets

## Description

Use the bidder's HTTP stack for the management application. Keep separate
executables, port settings and routes. Preserve the management health check.

## Solution

Management starts a `uWS::App` and registers `GET /health` through its own
router. The handler uses the shared `http::HttpHandler` signature and returns
HTTP 200 with `Content-Type: application/json` and body `{"status":"ok"}`.

The server listens on `0.0.0.0` using `MANAGEMENT_PORT` or the default port
8080. It requests exclusive use of the port so a second instance exits with
an error instead of sharing requests with the first instance.

Both applications use the same HTTP mocks for routing and response tests.
Process tests cover the default port, application-specific configuration,
invalid input and a second management process attempting to use a busy port.

## Files Affected

| File | Change |
| --- | --- |
| `src/apps/management/main.cpp` | Start uWebSockets and report listen failures. |
| `src/apps/management/routing.hpp`, `src/apps/management/routing.cpp` | Register the health route and instantiate the router for `uWS::App`. |
| `src/apps/management/handlers/HealthHandler.hpp`, `src/apps/management/handlers/HealthHandler.cpp` | Write the JSON response through the shared HTTP handler interface. |
| `cmake/apps_management.cmake` | Link management to the core HTTP target and remove Drogon and Trantor setup. |
| `.github/workflows/ci.yml`, `README.md` | Remove obsolete dependencies and document management startup. |
| `tests/apps/management/routing_test.cpp`, `tests/apps/management/handlers/HealthHandler_test.cpp` | Check route registration and JSON output with shared mocks. |
| `tests/mocks/management/MockRouter.hpp` | Remove the Drogon-specific router mock. |
| `tests/apps/management/main_test.cpp` | Verify a bind failure leaves the existing server healthy. |
| `Makefile`, `scripts/watch.py`, `tests/watch/test_watcher.py` | Include shared HTTP code and tests in management checks and watch coverage. |
| `CMakeLists.txt`, `CHANGELOG.md` | Record version 0.1.18. |
| `docs/tasks/00018_management_uwebsockets.md` | Document the migration. |
