# Name

Inject application services and list sample users

## Description

Use Boost.DI in management and bidder. Add a management route that lists
synthetic users through a service and a repository. Preserve the existing
health and bidder routes. Use five digits for task numbers throughout the
repository.

## Solution

Services live in `adbidable::core::services` and repositories in
`adbidable::core::repositories`. Each application owns its HTTP handlers,
routes and dependency configuration.

Each application creates its service-backed handler once before registering
routes. The handler owns its dependencies and remains alive until the
uWebSockets app shuts down. Only the two `dependencies.cpp` files use
Boost.DI. Tests can pass dependencies directly to constructors.

Management binds `UsersRepository` to `DummyUsersRepository`. Each
`GET /api/v1/users` request calls `UsersHandler`, then `UsersService::list()`,
then `UsersRepository::list()`. The handler serializes the returned
`std::vector<User>` as an array with HTTP 200. The response includes the
ID, email, first and last names, role label, active flag and deleted flag.
The dummy data is public and synthetic. An empty listing produces `[]`.

The bidder injects `BidRequestService` into `BidRequestHandler`. The service
validates OpenRTB bodies and serializes the result. The handler owns the
HTTP status mapping, body size limit and asynchronous request callbacks.

## Files Affected

| File | Change |
| --- | --- |
| `cmake/boost_di.cmake`, `cmake/apps.cmake`, `cmake/apps_{bidder,management}.cmake` | Pin Boost.DI 1.3.2 by checksum and link both application targets. |
| `cmake/core.cmake`, `cmake/tests.cmake` | Build separate users and bid request libraries and include their tests in the relevant app checks. |
| `src/apps/{bidder,management}/dependencies.{hpp,cpp}` | Construct handlers and bind the management repository. |
| `src/apps/{bidder,management}/main.cpp`, `src/apps/{bidder,management}/routing.{hpp,cpp}` | Keep handlers alive through the event loop and bind their callbacks. |
| `src/core/repositories/UsersRepository.hpp`, `src/core/repositories/DummyUsersRepository.{hpp,cpp}` | Provide the repository contract and two sample users. |
| `src/core/services/UsersService.hpp`, `src/apps/management/handlers/UsersHandler.{hpp,cpp}` | List users and return JSON. |
| `src/apps/bidder/handlers/BidRequestHandler.{hpp,cpp}`, `src/core/services/BidRequestService.{hpp,cpp}` | Separate OpenRTB processing from HTTP. |
| `tests/apps/{bidder,management}/{dependencies,routing}_test.cpp` | Exercise both startup configurations and route registration. |
| `tests/core/repositories/{UsersRepository,DummyUsersRepository}_test.cpp`, `tests/core/services/{UsersService,BidRequestService}_test.cpp` | Cover repository delegation, synthetic data and OpenRTB processing. |
| `tests/apps/management/{handlers/UsersHandler,main}_test.cpp`, `tests/apps/bidder/handlers/BidRequestHandler_test.cpp` | Check injection, empty results, JSON fields and repeated live requests. |
| `tests/mocks/http/MockRouter.hpp`, `tests/mocks/repositories/MockUsersRepository.hpp`, `tests/support/HttpClient.{hpp,cpp}` | Support bound callbacks, mock user listings and HTTP GET requests. |
| `scripts/watch.py`, `tests/watch/test_watcher.py` | Watch core services, repositories and their tests in the relevant app scopes. |
| `AGENTS.md`, `docs/tasks/*.md` | Record core namespaces, use five-digit task numbers, rename earlier documents and update links. |
| `README.md`, `CHANGELOG.md`, `CMakeLists.txt` | Document the endpoint and record version 0.1.21. |
