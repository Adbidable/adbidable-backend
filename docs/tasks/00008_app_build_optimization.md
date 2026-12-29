# Name

Application run and release targets

## Description

Provide Makefile targets for building and running individual applications and
separate targets for compiling optimized release binaries without launching them.

## Solution

- `run_bidder` and `run_management` depend on their respective normal build
  targets and execute the binary in `build/bin/`.
- `release_bidder` and `release_management` configure CMake in Release mode
  (compiler optimization `-O3` with GCC and Clang) and build only the requested
  executable, without starting it.
- Keep release artifacts in `build/release/bin/` to avoid changing the normal
  build configuration. Allow overriding the release directory independently.
- Verify the target commands, build both configurations, and exercise the
  actual application health endpoints.

## Files Affected

| File | Change |
| --- | --- |
| `Makefile` | Add normal run and optimized release targets. |
| `tests/build/test_makefile.py` | Validate the Makefile commands and directory selection. |
| `cmake/tests.cmake` | Register the Makefile tests with CTest. |
| `README.md` | Document the new commands and release output directory. |
| `docs/tasks/00008_app_build_optimization.md` | Document the feature. |
