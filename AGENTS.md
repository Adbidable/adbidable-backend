# Development Rules

## 1. Clean Code

- Follow the practices described in Robert C. Martin's *Clean Code*.
- Use meaningful names, small focused functions, clear responsibilities, and simple interfaces.
- Avoid unnecessary complexity, duplication, and speculative abstractions. Prefer readable, self-explanatory code.
- Keep declarations in `.hpp` files and implementations in `.cpp` files. Keep template definitions in headers when callers need them for instantiation. Define routes in `routing.cpp`, configure DI in `dependencies.cpp`, and implement each handler in its matching `.cpp` file.
- Keep services in `src/core/services/` under `adbidable::core::services` and repositories in `src/core/repositories/` under `adbidable::core::repositories`. Configure dependency injection in each application.
- Give each distinct HTTP action its own handler class. Register one DI-created `BidRequestHandler` callback for all five bidder POST routes.
- Each handler has a single non-static `handle(response, request)` method. Create every handler through the application's DI injector and inject all dependencies through the constructor. Use the default constructor when there are no dependencies.
- Order C/C++ includes by group: standard-library headers first, third-party package headers second, and project-local headers last. Separate the groups with blank lines and keep the ordering consistent within each group.
- Format C++ JSON object initializers across multiple lines, even for single-field objects. Put each key-value pair on its own line, include a trailing comma after the last pair, and place the closing brace on a separate line.

## 2. Modern C++

- Use C++26 (`std=c++26`) as the project standard.
- Prefer modern standard-library facilities, RAII, type safety, and C++26 language features where supported by the project's toolchain and appropriate to the problem.
- Preserve the C++26 requirement in CMake; do not downgrade the standard.

## 3. Task Planning

- Inspect the relevant code and requirements before proposing changes.
- Prepare and present a task plan before requesting approval to execute it.
- Include the proposed solution, affected files, implementation steps, and testing strategy in the plan.
- Wait for approval before starting implementation.

## 4. Task Documentation

- Document each task in `docs/tasks/$NNNNN_$FEATURE_SLUG.md`.
- Use the next available sequential five-digit number and a descriptive lowercase snake_case feature slug (for example, `docs/tasks/00001_user_management.md`). Do not reuse existing task numbers.
- Include these sections in every task document:
  - **Name** — the task or feature name.
  - **Description** — the requirements and purpose.
  - **Solution** — the implementation approach and decisions.
  - **Files Affected** — the paths of added, modified, or removed files and a brief explanation of each change.
- Keep the document consistent with the implemented solution.

### Versioning

- Use `0.1.$LATEST_TASK_NUMBER` for the project version. Take the highest numeric task prefix in `docs/tasks/` and omit leading zeros. For example, task `00015` gives `0.1.15`.
- When updating the version, use the same value in `CMakeLists.txt` and `CHANGELOG.md`.

## 5. Testing

- Add or update unit and integration tests for every functional change.
- Mirror each source path in `tests/` with the exact basename and case plus `_test.cpp`. Matching `.cpp` and `.hpp` files share one test. Cover header-only files and `.inc` lists too.
- Keep reusable mocks in `tests/mocks/` and fixtures and test utilities in `tests/support/`. Use C++ for application tests, including integration tests. Keep tooling checks under `tests/build/`.
- Use GoogleTest for C++ unit tests and register tests with CTest using the existing project conventions.
- Cover expected behavior, edge cases, and error conditions. Integration tests must exercise the actual interaction between relevant components or running applications.
- Run `make test` and `make format-check` before considering an implementation complete, unless explicitly instructed otherwise. Report any failures or tests that could not run.

## 6. Commit Messages

- Follow Conventional Commits using `<type>(<scope>): <description>`.
- Use a lowercase type and a meaningful lowercase scope, such as `bidder`, `management`, `helpers`, `structs`, `makefile`, `cmake`, `ci`, or `docs`.
- Use the appropriate commit type: `feat`, `fix`, `refactor`, `perf`, `test`, `docs`, `build`, `ci`, or `chore`.
- Write the description in the imperative mood, without trailing punctuation, and keep the entire subject within 72 characters.
- Keep commits focused on a single logical change. Add a body explaining what changed and why when the subject alone is insufficient.
- Mark breaking changes with `!` before the colon and describe the impact in a `BREAKING CHANGE:` footer.
- Avoid vague commit messages such as `updates`, `fixes`, or `changes`.

Examples:

```text
feat(bidder): add configurable HTTP port
fix(ci): install missing UUID dependency
build(cmake): consolidate build modules
refactor(helpers): simplify environment parsing
test(makefile): cover scoped checks
```
