# Name

Remove unused HTTP dependencies

## Description

Check the build for remaining Drogon dependencies after the management
migration and remove libraries that neither application needs.

## Solution

The migration removed Drogon, Trantor, JsonCpp, OpenSSL and UUID from the
active build. Old CMake build directories can still contain their cached
settings and downloaded sources.

Both applications expose HTTP routes and use no WebSocket compression.
Define `UWS_NO_ZLIB` on the uWebSockets interface target so all consumers
compile the headers with compression disabled. Drop the zlib package lookup,
link target and CI installation. Keep thread support for the event loop,
Boost for OpenRTB and HTTP tests, and GoogleTest and GoogleMock for tests.

## Files Affected

| File | Change |
| --- | --- |
| `cmake/uwebsockets.cmake` | Disable WebSocket compression and remove the zlib dependency. |
| `.github/workflows/ci.yml` | Drop the zlib development package. |
| `README.md` | Update build requirements. |
| `CMakeLists.txt`, `CHANGELOG.md` | Record version 0.1.19. |
| `docs/tasks/00019_http_dependencies.md` | Document the dependency review. |
