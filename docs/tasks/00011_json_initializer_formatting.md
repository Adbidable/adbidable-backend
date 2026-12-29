# Name

Multiline C++ JSON object initializers

## Description

Make JSON response fields easier to scan in C++ code and tests.

## Solution

Put each key-value pair on its own line and close the object on a separate
line. A trailing comma after the final pair preserves this layout with the
current clang-format settings, including for single-field objects.

## Files Affected

| File | Change |
| --- | --- |
| `AGENTS.md` | Document the JSON formatting rule. |
| `src/apps/bidder/handlers/BidRequestHandler.cpp` | Reformat four response objects. |
| `tests/ortb/structs/json_test.cpp` | Reformat the serialization test object. |
| `docs/tasks/00011_json_initializer_formatting.md` | Record the formatting decision. |
