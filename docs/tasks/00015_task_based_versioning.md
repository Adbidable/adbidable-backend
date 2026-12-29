# Name

Adbidable 0.1.15

## Description

Record the JSON behavior change, shared HTTP API and build updates since 0.0.1.

## Solution

Use `0.1.$LATEST_TASK_NUMBER` and read the highest task number as a decimal
integer. This task is 00015, so the project version is 0.1.15.
Call out last-value-wins handling for duplicate keys and the Boost.PFR dependency
in the changelog. Check the version in the configured CMake project and run
the full test and formatting targets before pushing the signed commits.

## Files Affected

| File | Change |
| --- | --- |
| `AGENTS.md` | Define the task-based versioning rule. |
| `CMakeLists.txt` | Set the project version to 0.1.15. |
| `CHANGELOG.md` | Record 0.1.15 and summarize the preceding 0.0.1 baseline. |
| `docs/tasks/00015_task_based_versioning.md` | Document the version decision. |
