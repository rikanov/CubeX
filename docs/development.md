# Development guidelines

## Architecture

- `lib/`: mathematical model, algebra, solver and strategy development.
- `app/`: application coordination, terminal I/O and graphical rendering.
- `docs/`: mathematical and architectural documentation.
- `tests/`: automated tests registered with CTest.

The mathematical library must not depend on application modules or external UI libraries. Plain string representations and standard stream operators are permitted in the library; terminal-specific formatting belongs to the CLI.

Prefer small algebraic value types, composition over inheritance, and zero-cost abstractions. Apply SOLID, KISS, DRY and YAGNI pragmatically. Optimize based on measurements rather than speculation.

## Branches and continuous integration

| Branch pattern | Purpose | CI on push |
| --- | --- | --- |
| `main` | Stable integration branch | Yes |
| `feature/**` | New functionality | Yes |
| `fix/**` | Bug fixes | Yes |
| `refactor/**` | Structural changes | Yes |
| `test/**` | Automated tests | Yes |
| `docs/**` | Documentation | No |
| `chore/**` | Repository maintenance | No |

Pull requests targeting `main` trigger CI regardless of the source branch name. Manual workflow dispatch is also configured. Merge only after all required checks pass. Configure branch protection or a ruleset to enforce this policy.

## Commit messages

Use Conventional Commits: `<type>(<optional scope>): <description>`.

| Prefix | Purpose |
| --- | --- |
| `feat:` | New functionality |
| `fix:` | Bug fixes |
| `refactor:` | Structural changes without intended functional changes |
| `build:` | Build system and dependencies |
| `ci:` | Continuous integration configuration |
| `test:` | Automated tests |
| `docs:` | Documentation |
| `perf:` | Performance improvements |
| `style:` | Formatting without semantic changes |
| `chore:` | Other maintenance |

Examples:

```text
refactor: decouple mathematical library from CLI
build: migrate to target-based CMake configuration
ci: configure development branch builds
test: verify orientation composition
docs: document development conventions
```

Keep commits focused and use concise English descriptions.

## Formatting and verification

Use the repository's `.clang-format` and `.clang-tidy` configurations. Match the formatter version used by CI when checking formatting. Review staged changes before committing.

Use C++20 and target-based CMake. Verify both the application build and the standalone mathematical library build. CI currently builds with GCC and Clang in Debug and Release configurations.

Keep automated tests outside `app/main.cpp`. Use CTest to register test executables and ensure failures remain detectable in Release builds. Add CTest execution to CI as the test suite is introduced.

## Documentation

Write documentation in English. Explain mathematical concepts, invariants and cross-module relationships in Markdown. Keep header comments concise and focused on non-obvious contracts. Prefer readable implementations over comments explaining individual implementation steps.
