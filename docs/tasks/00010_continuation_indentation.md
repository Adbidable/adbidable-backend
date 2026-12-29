# Name

Two-space continuation indentation

## Description

Align continuation indentation with the project's two-space block indentation.

## Solution

Set `ContinuationIndentWidth` to 2 and retain `ColumnLimit` at 80.
Clang-format still chooses where to wrap method chains.

## Files Affected

| File | Change |
| --- | --- |
| `.clang-format` | Set the continuation width. |
| `src/apps/bidder/handlers/BidRequestHandler.cpp`, `src/apps/bidder/handlers/HealthHandler.cpp` | Reformat wrapped expressions. |
| `src/apps/management/handlers/HealthHandler.cpp` | Reformat wrapped expressions. |
| `src/ortb/json/common.hpp`, `src/ortb/json/decode.cpp`, `src/ortb/json/encode.cpp` | Reformat continuations. |
| `src/core/structs/User.cpp` | Reformat continuations. |
| `tests/core/structs/user_test.cpp`, `tests/ortb/structs/json_test.cpp` | Apply the same formatting to tests. |
| `docs/tasks/00010_continuation_indentation.md` | Document the formatting change. |
