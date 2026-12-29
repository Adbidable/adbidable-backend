# Name

Remove Makefile watch mode

## Description

Retire the file watcher introduced in [task 00002](00002_watch_tasks.md)
and keep the build and test commands available for manual use.

## Solution

Remove the five watch targets, their Python script and the CTest entry for
the watcher tests. Keep `make test`, `make check_bidder`, `make check_management`
and `make check_structs`. Each check builds and runs its tests once.
CTest still uses Python for the Makefile tests.

## Files Affected

| File | Change |
| --- | --- |
| `Makefile` | Remove watch targets, their phony declarations and unused variables. |
| `scripts/watch.py`, `tests/watch/test_watcher.py` | Delete the watcher and its tests. |
| `cmake/tests.cmake` | Remove the watcher test registration. |
| `tests/build/test_makefile.py` | Check that each scoped target configures, builds and runs CTest once. |
| `AGENTS.md`, `README.md` | Update tooling guidance and document the remaining test commands. |
| `CMakeLists.txt`, `CHANGELOG.md` | Record version 0.1.23. |
| `docs/tasks/00023_remove_watch_mode.md` | Document the removal. |
