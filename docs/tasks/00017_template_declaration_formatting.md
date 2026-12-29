# Name

Separate template parameter lists from declarations

## Description

Keep template parameter lists above their declarations even when both fit on
one line.

## Solution

Set `BreakTemplateDeclarations` to `Yes` in clang-format and apply the rule to
C++ sources and tests. The 80-column limit remains unchanged.

## Files Affected

| File | Change |
| --- | --- |
| `.clang-format` | Require a line break after template parameter lists. |
| `src/apps/bidder/routing.hpp`, `src/apps/management/routing.hpp` | Format both route registration templates. |
| `src/ortb/json.hpp`, `src/ortb/json/common.hpp`, `src/ortb/json/decode.cpp`, `src/ortb/json/encode.cpp` | Format OpenRTB template declarations. |
| `tests/support/ortb/json.hpp` | Format the shared JSON test helper. |
| `CMakeLists.txt`, `CHANGELOG.md` | Record version 0.1.17. |
| `docs/tasks/00017_template_declaration_formatting.md` | Document the formatting rule. |
