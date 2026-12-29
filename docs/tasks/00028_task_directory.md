# Name

Move task documents to a dedicated directory

## Description

Keep numbered task documents together under `docs/tasks/` and preserve
their existing filenames and task numbers.

## Solution

Move tasks 00001 through 00027 into `docs/tasks/`. Update the task index,
changelog links and file references in the task documents. Use the highest
task number in the new directory to determine the project version.

## Files Affected

| File | Change |
| --- | --- |
| `docs/tasks/*.md` | Move existing tasks, update their path references and record task 00028. |
| `README.md` | Update the task index and version example. |
| `CHANGELOG.md` | Update task links and record version 0.1.28. |
| `AGENTS.md` | Use the new directory for task numbering and versioning. |
| `CMakeLists.txt` | Set the project version to 0.1.28. |
