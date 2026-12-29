# Name

Development build and test watchers

## Description

Provide Makefile watch commands that automatically build and test affected
components when project files change, without leaving applications running.

## Solution

- Use a Python standard-library watcher for bidder, management, structs, tests,
  and combined scopes, with a one-second debounce and failure recovery.
- Run an initial check, detect added, changed, and deleted files, then rebuild
  incrementally and run the appropriate CTest tests.
- Label CTest tests by component so targeted checks build and test only their
  respective components. The combined watcher coalesces overlapping work into
  the full test suite.
- Serialize watcher build and test commands with a shared file lock to protect
  the CMake build directory and prevent conflicts on port 8080.
- Stop the watcher and active check cleanly on interruption.

## Files Affected

| File | Change |
| --- | --- |
| `Makefile` | Watch and component check targets. |
| `scripts/watch.py` | File monitoring, debouncing, and check coordination. |
| `cmake/tests.cmake` | Component test labels and watcher test registration. |
| `tests/watch/test_watcher.py` | Tests for change detection and failure recovery. |
| `README.md` | Usage of watch commands. |
| `docs/tasks/00002_watch_tasks.md` | Documents the feature. |
