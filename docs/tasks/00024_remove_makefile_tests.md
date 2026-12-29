# Name

Remove the Python Makefile tests

## Description

Remove the last project-owned Python test and the local Python requirement.
Keep the C++26 standard check, unit tests and HTTP integration tests.

## Solution

Delete the Makefile dry-run suite and remove its CTest registration and
required Python interpreter lookup. The suite previously checked the command
sequences for run, release and scoped test targets, plus build directory
overrides. The Make targets remain available. CI still uses Python to install
its pinned CMake version.

## Files Affected

| File | Change |
| --- | --- |
| `tests/build/test_makefile.py` | Remove the four Makefile command checks. |
| `cmake/tests.cmake` | Remove the required interpreter lookup and the Makefile test. |
| `README.md` | Update local requirements, test guidance and the task index. |
| `CMakeLists.txt`, `CHANGELOG.md` | Record version 0.1.24. |
| `docs/tasks/00024_remove_makefile_tests.md` | Document the change in test coverage. |
