# Development handbook

Practical reference for the [development guidelines](development.md). Run shell commands from the repository root unless stated otherwise. Examples use Bash on Linux.

## Development environment

The project uses C++20, CMake (minimum 3.16), Ninja, GCC or Clang, and CTest. KDevelop is an optional IDE. Application builds additionally require GLFW, OpenGL and, on Linux, Readline and ncurses development dependencies.

Check installed tools:

``` bash
git --version
cmake --version
ninja --version
g++ --version
clang++ --version
clang-format --version
```

Enable the repository's pre-commit hook in each local clone:

``` bash
git config --local core.hooksPath .githooks
```

## Branch naming conventions

  Branch pattern   Purpose                     CI on push
  ---------------- --------------------------- ------------
  `main`           Stable integration branch   Yes
  `feature/**`     New functionality           Yes
  `fix/**`         Bug fixes                   Yes
  `refactor/**`    Structural changes          Yes
  `test/**`        Automated tests             Yes
  `docs/**`        Documentation               No
  `chore/**`       Repository maintenance      No

Use concise descriptive names, for example `test/algebra` or `docs/development-workflow`. All pull requests targeting `main` trigger CI regardless of source branch. Manual workflow dispatch is also available.

Start a branch from an up-to-date `main` with a clean working tree:

``` bash
git status
git switch main
git pull --ff-only
git switch -c docs/development-workflow
```

## Commit message conventions

Use Conventional Commits: `<type>(<optional scope>): <description>`.

  Prefix        Purpose
  ------------- --------------------------------------------------------
  `feat:`       New functionality
  `fix:`        Bug fixes
  `refactor:`   Structural changes without intended functional changes
  `build:`      Build system and dependencies
  `ci:`         Continuous integration configuration
  `test:`       Automated tests
  `docs:`       Documentation
  `perf:`       Performance improvements
  `style:`      Formatting without semantic changes
  `chore:`      Other maintenance

Keep commits focused and use concise English descriptions. Separate implementation changes from new verification tests where practical.

``` text
refactor(algebra): separate Spin values from iteration
fix(algebra): normalize Turn identifiers modulo 4
test(algebra): add exhaustive Spin interface tests
docs: define the five-stage development lifecycle
```

Review and commit selected changes:

``` bash
git diff
git add <path>
git diff --cached
git commit -m "type(scope): description"
```

## Source code formatting

Use `.clang-format` and `.clang-tidy` from the repository. Match the formatter version reported by CI to avoid version-dependent differences.

Format a selected file:

``` bash
clang-format -i path/to/file.cpp
```

Check all tracked C++ source files, including inline implementation files:

``` bash
git ls-files -z '*.h' '*.cpp' '*.inl' |
  xargs -0 -r clang-format --dry-run --Werror
```

To format those files in place, replace `--dry-run --Werror` with `-i`. Review the resulting diff before staging. The pre-commit hook checks staged content, so restage corrected files before retrying a failed commit.

## Local build and testing

Use separate build directories for different compilers and configurations. Do not reuse a CMake cache when switching compilers.

### GCC application build

``` bash
cmake -S . -B build -G Ninja \
  -DCMAKE_CXX_COMPILER=g++ \
  -DCMAKE_BUILD_TYPE=Debug \
  -DCUBEX_BUILD_APP=ON -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure --no-tests=error
```

### Clang standalone library build

``` bash
cmake -S . -B build-clang -G Ninja \
  -DCMAKE_CXX_COMPILER=clang++ \
  -DCMAKE_BUILD_TYPE=Debug \
  -DCUBEX_BUILD_APP=OFF -DBUILD_TESTING=ON
cmake --build build-clang --parallel
ctest --test-dir build-clang --output-on-failure --no-tests=error
```

For Release verification, repeat configuration with a separate directory (for example `build-gcc-release`) and `-DCMAKE_BUILD_TYPE=Release`. Use `CUBEX_BUILD_APP=OFF` to verify the mathematical library without UI dependencies.

### CTest quick reference

  ---------------------------------------------------------------------------------------------------
  Command                                                         Purpose
  --------------------------------------------------------------- -----------------------------------
  `ctest --test-dir build -N`                                     List registered tests

  `ctest --test-dir build --output-on-failure --no-tests=error`   Run all tests

  `ctest --test-dir build -R '^Spin$' --output-on-failure`        Run the Spin test

  `ctest --test-dir build --rerun-failed --output-on-failure`     Repeat failed tests
  ---------------------------------------------------------------------------------------------------

Always rebuild before running tests. CTest does not compile changed sources automatically. In KDevelop, configure a build dependency that includes the test executables, not just the library target.

## Continuous integration

### GitHub Actions

Workflow: `.github/workflows/ci.yml`. The inspected baseline uses Ubuntu 24.04, Ninja and the following five checks:

  --------------------------------------------------------------------------------------------
  Check                               Purpose
  ----------------------------------- --------------------------------------------------------
  C++ formatting                      Validate formatter configuration and source formatting

  gcc - Debug                         GCC Debug build

  gcc - Release                       GCC Release build

  clang - Debug                       Clang Debug build

  clang - Release                     Clang Release build
  --------------------------------------------------------------------------------------------

The build matrix uses `fail-fast: false` so failures in one configuration do not cancel the others. The workflow can also be started manually from the repository's Actions tab.

### Configuration verification and pending improvements

The available repository snapshot predates the merged algebra verification pull request. Confirm the current workflow and hook before applying these changes. The inspected baseline builds test executables but does not execute CTest, and checks only `.h` and `.cpp` formatting.

If not already present, add this step after the build step in the matrix job:

``` yaml
- name: Test
  run: ctest --test-dir build --output-on-failure --no-tests=error
```

Ensure `BUILD_TESTING` is enabled. Extend the formatting workflow and the staged-file filter in `.githooks/pre-commit` to include `'*.inl'`. The desired formatting workflow command is:

``` bash
git ls-files -z '*.h' '*.cpp' '*.inl' |
  xargs -0 -r clang-format --dry-run --Werror
```

These are configuration recommendations, not confirmation that the current remote workflow already implements them.

### Required checks and branch protection

In GitHub repository settings, configure a ruleset or branch protection for `main`:

-   Require a pull request before merging.
-   Require the five checks listed above and an up-to-date branch.
-   Require conversation resolution.
-   Prevent force pushes and deletion of `main`.
-   For the current single-author workflow, no mandatory external approval is required.

Verify the exact check names in GitHub before selecting them. The repository settings, rather than this document, determine actual enforcement.

## Pull request workflow

1.  Complete local review, formatting, build and tests.

2.  Push the development branch:

    ``` bash
    git push -u origin HEAD
    ```

3.  Open a pull request targeting `main`. Use a concise English title and describe the changes, rationale, verification and known limitations.

4.  Review the diff and all CI results. Correct failures on the same development branch and push again.

5.  If GitHub requires an update from `main`, use **Update branch** (merge option) and wait for fresh checks. Alternatively, with a clean working tree on the development branch:

    ``` bash
    git fetch origin
    git merge origin/main
    git push
    ```

6.  Resolve any review conversations and merge only after required checks pass. Prefer **Create a merge commit**.

### Troubleshooting

For a formatting failure, compare local and CI formatter versions and inspect the reported files. For a build failure, reproduce the failing compiler and configuration locally. For a CTest failure, inspect the test output rather than relying on successful compilation.

A compiler-specific constexpr evaluation limit is not necessarily a mathematical defect. Investigate whether a large compile-time test can be divided into independent constant expressions without reducing coverage.

## Post-merge cleanup

After confirming that the pull request was merged:

``` bash
git switch main
git pull --ff-only
git branch -d <merged-branch>
git fetch --prune
```

If the remote development branch still exists and is no longer needed, delete it through GitHub or with `git push origin --delete <merged-branch>`. Do not force-delete an unmerged local branch merely to bypass a warning.

Complete the post-review and learning stage described in the [development guidelines](development.md) before moving on to the next component.
