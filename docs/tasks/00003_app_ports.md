# Name

Environment-configurable application ports

## Description

Allow management and bidder to use independent ports via `MANAGEMENT_PORT`
and `BIDDER_PORT`, retaining 8080 if the respective variable is absent.

## Solution

- Keep environment-related utilities in `src/core/helpers/env.cpp` and `env.hpp`.
- Read and validate the port using `std::getenv`, `std::from_chars`, and
  `std::expected`. Reject invalid values before either application starts.
- Link the shared helper into both applications.
- Test the default, configured, and invalid ports using unit tests and actual
  HTTP requests to running applications. Isolate test environments from port
  variables in the caller's shell.
- Include helper changes and tests in both application watchers.

## Files Affected

| File | Change |
| --- | --- |
| `src/core/helpers/env.cpp`, `src/core/helpers/env.hpp` | Shared environment port reader. |
| `src/apps/bidder/main.cpp` | Read `BIDDER_PORT` before listening. |
| `src/apps/management/main.cpp` | Read `MANAGEMENT_PORT` before listening. |
| `CMakeLists.txt`, `cmake/core.cmake` | Register the shared helpers library. |
| `cmake/apps_bidder.cmake`, `cmake/apps_management.cmake` | Link the helpers library. |
| `cmake/tests.cmake`, `Makefile` | Build and register helper and application configuration tests. |
| `tests/core/helpers/env_test.cpp` | Unit tests for default, valid, and invalid ports. |
| `tests/apps/server_test_support.py`, `tests/apps/port_config_test.py` | Support and integration tests for configured ports. |
| `scripts/watch.py`, `tests/watch/test_watcher.py` | Watch shared helper sources and tests. |
| `README.md` | Document port environment variables. |
| `docs/tasks/00003_app_ports.md` | Documents the feature. |
