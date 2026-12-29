# Name

Register routes with callbacks that own their injected handlers

## Description

Let bidder and management call `register_routes(app)` without creating or
passing handler objects in `main.cpp`. Preserve the existing HTTP endpoints
and support route registration with a mock router.

## Solution

Each application's `dependencies.cpp` configures Boost.DI and returns an
HTTP callback for its service-backed route. Static handlers such as health
checks still register directly.

`di::make_callback<Handler>` asks the injector for a handler by value because
Boost.DI gives shared pointer requests singleton scope by default. It places
the new handler in a shared pointer and binds it to `Handler::handle`.
Copies of the callback share the same handler, and separate registrations
get independent instances. The registered callback keeps the handler alive
after the injector goes out of scope, including during chunked bid requests.

## Files Affected

| File | Change |
| --- | --- |
| `src/core/helpers/di.hpp` | Bind an injected handler to a copyable callback. |
| `src/apps/{bidder,management}/dependencies.{hpp,cpp}` | Return HTTP callbacks from the application factories. |
| `src/apps/{bidder,management}/routing.{hpp,cpp}` | Register callbacks and instantiate the one-argument template for uWebSockets. |
| `src/apps/{bidder,management}/main.cpp` | Pass only the app to route registration. |
| `tests/core/helpers/di_test.cpp` | Check callback lifetime, copying and independent registrations. |
| `tests/apps/{bidder,management}/routing_test.cpp` | Verify each mock router receives the expected routes and callbacks. |
| `tests/apps/{bidder,management}/dependencies_test.cpp`, `tests/apps/management/main_test.cpp` | Exercise both apps over HTTP after registration, including repeated user listings and a chunked bid after a rejected request. |
| `README.md`, `CHANGELOG.md`, `CMakeLists.txt` | Document callback ownership and record version 0.1.25. |
