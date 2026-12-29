# Name

Consolidate CMake configuration into modules

## Description

Replace separate `CMakeLists.txt` files in application, library, and test
directories with one root CMake entry point and six focused build modules in
`cmake/`. Preserve existing build targets, C++26, dependency versions, and test
coverage.

## Solution

- Keep the project declaration in the root `CMakeLists.txt` and load the core,
  structs, applications, and optional test modules from it.
- Use `apps.cmake` to load the management and bidder modules. Each application
  module declares its own dependencies and executable target.
- Declare source and test paths relative to the project root using `include()`
  rather than `add_subdirectory()` for project modules.
- Isolate Drogon's dependency-specific settings in a CMake `block()` so its
  C++20 compatibility setting and disabled dependency tests do not override the
  project's C++26 standard or `BUILD_TESTING` option.
- Preserve the existing Makefile commands, dependency versions, executable
  output directory, CTest registrations, and shared port lock for HTTP
  integration tests.

## Files Affected

| File | Change |
| --- | --- |
| `CMakeLists.txt` | Single project entry point and module includes. |
| `cmake/core.cmake` | Shared build settings and C++26 validation. |
| `cmake/apps.cmake` | Includes both application modules. |
| `cmake/apps_bidder.cmake` | Bidder dependencies and executable. |
| `cmake/apps_management.cmake` | Management dependencies and executable. |
| `cmake/structs.cmake` | Shared structs library and alias. |
| `cmake/tests.cmake` | Unit and integration test definitions. |
| `src/structs/CMakeLists.txt` | Removed after migrating the shared library definition. |
| `src/apps/management/CMakeLists.txt` | Removed after migrating the management build configuration. |
| `src/apps/bidder/CMakeLists.txt` | Removed after migrating the bidder build configuration. |
| `tests/CMakeLists.txt` | Removed after migrating the test configuration. |
| `docs/tasks/00001_cmake_consolidation.md` | Documents the complete CMake consolidation. |
