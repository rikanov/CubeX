# Development guidelines

## Development philosophy

CubeX is a software engineering, mathematical exploration and self-directed learning project. Its goals are to develop a mathematically sound Rubik's Cube solving framework, explore original algorithmic ideas and deepen the author's knowledge of mathematics and modern C++.

The development process is valuable in its own right. Correctness, understanding and maintainability take precedence over delivery speed. Challenging problems provide opportunities for both independent discovery and the acquisition of new knowledge.

## Architecture

-   `lib/`: mathematical model, algebra, solver and strategy development.
-   `app/`: application coordination, terminal I/O and graphical rendering.
-   `docs/`: mathematical and architectural documentation.
-   `tests/`: automated tests registered with CTest.

The mathematical library must not depend on application modules or external UI libraries. Plain string representations and standard stream operators are permitted in the library; terminal-specific formatting belongs to the CLI.

Prefer small algebraic value types, composition over inheritance and zero-cost abstractions. Apply SOLID, KISS, DRY and YAGNI pragmatically.

### Value semantics and functional transformations

Mathematical value types should favor non-mutating operations that return new values. Interfaces should reflect mathematical semantics as closely as practical.

- Prefer `const` member functions for non-mutating operations.
- Use `constexpr` wherever appropriate.
- Use `[[nodiscard]]` when discarding a returned value is likely to indicate a programming error.
- Introduce mutating alternatives only when justified by concrete requirements.
- Prefer readable implementations over speculative performance optimizations.

These principles apply primarily to mathematical value types. Stateful components may modify their internal state when required by their responsibilities.

## Development lifecycle

Each component follows a five-stage development cycle. The stages are iterative rather than strictly linear: discoveries during verification or review may require revisiting the specification or implementation.

### 1. Specification & Design

-   Clarify the mathematical and computational role of the component.
-   Define its interface, invariants, preconditions and expected behaviour.
-   Consider future use cases without introducing premature abstractions.
-   Implement the component where necessary.

### 2. Self-Review & Refinement

-   Review the implementation, including AI-assisted critical review where useful.
-   Examine mathematical correctness, readability and maintainability.
-   Correct defects, simplify the implementation and refine the interface.
-   Build the revised implementation and run existing tests before committing the implementation changes separately from new tests.

### 3. Verification & Testing

-   Derive tests from the specification rather than from implementation details.
-   Use independent reference models wherever practical.
-   Prefer exhaustive verification when the state space permits it.
-   Combine compile-time and runtime verification as appropriate.
-   Ensure runtime failures remain detectable in Release builds.
-   Commit new tests separately from implementation changes.

### 4. Continuous Integration

Continuous integration provides a reproducible integration gate, complementing local review and verification rather than replacing them.

The required checks comprise source formatting and builds with GCC and Clang in both Debug and Release configurations. Automated runtime tests should also execute through CTest in every build configuration; successful compilation alone does not establish that runtime tests passed.

Development takes place on dedicated branches. Changes enter `main` through pull requests after all required checks pass and review conversations are resolved. The branch must be up to date with `main` before merging. Changes introduced by updating the branch must be covered by fresh checks.

Pull requests should describe the purpose, important design decisions, verification performed and known limitations. Prefer a conventional merge commit to preserve the development history. Keep the local integration branch synchronized after merging.

For branch names, commit conventions, commands, configuration details and troubleshooting, see the [Development handbook](development_howto.md).

### 5. Post-Review & Learning

-   Revisit unfamiliar language features, mathematical tools and engineering techniques encountered during development.
-   Understand why each technique works, what limitations it has and which alternatives exist.
-   Explore possible applications elsewhere in the project.
-   Evaluate the development decisions and incorporate lessons into subsequent cycles.

Self-review primarily improves the software; post-review primarily develops the author's understanding. A successful merge completes integration, but not necessarily the learning process.

### Performance and Optimization

Performance is an important engineering consideration, but it must not take precedence over mathematical correctness, clarity, and verifiability.

Avoiding premature optimization does not imply avoiding thorough design. Mathematical exploration, algorithmic experiments, and the evaluation of alternative representations are encouraged during the Specification & Design phase. Rejected ideas and negative experimental results are valuable outcomes of this process.

The YAGNI principle limits unnecessary implementation complexity, not intellectual exploration.

Optimization shall follow these principles:

- **Correctness first.** Establish a working and verified implementation before introducing performance-driven complexity.
- **Evidence-based decisions.** Optimization must address an identified performance requirement or a measurable bottleneck.
- **Separate development tasks.** Performance optimization shall be handled through dedicated development tickets.
- **Behavioral preservation.** Optimization must preserve the public interface, documented contract, and externally observable behavior of the component.
- **Regression verification.** All existing correctness tests must continue to pass without weakening their requirements.
- **Measurable improvement.** Performance gains must be demonstrated through reproducible comparative measurements.
- **Proportional complexity.** Additional implementation complexity and resource consumption must be justified by the achieved improvement.

A straightforward reference implementation should be retained when it provides an independent means of verifying an optimized algorithm.

Optimization is not an end in itself. Its purpose is to improve a working solution without compromising its correctness, maintainability, or mathematical integrity.
> Explore freely. Design carefully. Implement simply. Verify rigorously. Optimize deliberately.

## AI-assisted development

CubeX uses OpenAI's ChatGPT as a collaborative engineering and educational tool. The original mathematical model, algorithmic concepts and project direction originate from the author.

The following principles govern AI assistance:

-   **Transparency:** openly acknowledge AI contributions and describe their role.
-   **Human ownership:** the author retains control over design decisions, acceptance of contributions and responsibility for the software.
-   **Critical evaluation:** AI-generated suggestions may be incorrect and must be reviewed rather than accepted on authority.
-   **Independent verification:** human-written and AI-generated code are subject to the same quality requirements. Reference models should be independent of the implementation being tested.
-   **Knowledge acquisition:** AI assistance should support understanding, not substitute for it. Accepted implementations must be understood by the author.
-   **Creative autonomy:** preserve opportunities for independent mathematical and algorithmic discovery. Delegate routine implementation where appropriate, without delegating the intellectual goals of the project.

  -------------------------------------------------------------------------------------------------------
  Development stage                   Role of AI assistance
  ----------------------------------- -------------------------------------------------------------------
  Specification & Design              Discuss concepts, challenge assumptions and explore alternatives.

  Self-Review & Refinement            Identify defects, analyse contracts and suggest improvements.

  Verification & Testing              Propose test cases, reference models and verification techniques.

  Continuous Integration              Assist with infrastructure, diagnostics and documentation.

  Post-Review & Learning              Explain unfamiliar techniques and explore further applications.
  -------------------------------------------------------------------------------------------------------

AI assistance is not primarily intended to maximize development speed. It should improve the quality of engineering decisions and deepen understanding. Incorrect suggestions and their corrections are valuable learning opportunities; AI review is not independent proof of correctness.

> Implementation can be delegated; understanding and responsibility cannot.

## Quality principles

Use C++20 and target-based CMake. Verify both the application build and the standalone mathematical library build. Use the repository's `.clang-format` and `.clang-tidy` configurations and review staged changes before committing.

Keep automated tests outside `app/main.cpp` and register them with CTest. Prefer clear contracts, simple representations and measurable performance improvements over speculative optimization.

### Documentation consistency

Documentation is an integral part of the implementation and must remain consistent with the code.
Whenever a documented class is modified, its associated specification and other affected documentation must be reviewed and updated where necessary.
Changes affecting public interfaces, semantics, invariants, preconditions, postconditions, design decisions, or verification coverage must be reflected in the corresponding documentation before integration.
Documentation updates required by an implementation change are part of that change, not optional follow-up tasks.
Class specifications should summarize verification objectives and identify the associated tests. Detailed test documentation, when justified, should be maintained separately.

### Class specification structure

Class specifications must be written in English using Markdown and maintained in the `docs/classes/` directory.
Each class should have a dedicated documentation file named after the class using lowercase letters.
Class specifications should follow the following standard structure:

-   **ClassName**
-   **Purpose**
-   **Responsibilities**
-   **Mathematical foundations**
-   **Public interface**
-   **Invariants**
-   **Preconditions** and **postconditions**
-   **Design decisions**
-   **Verification**


This structure provides a common organizational framework rather than a rigid template. Additional sections may be introduced depending on the purpose, complexity, and specific characteristics of the class. Sections that are not applicable may be omitted.

Class specifications should describe the responsibilities, semantics, contracts, and design rationale of the class rather than merely reproduce its implementation.
Detailed mathematical derivations and proofs should be maintained in the mathematical documentation and referenced from the corresponding class specifications.
Implementation-specific supporting classes, such as lookup tables, may be documented within the specification of the class they support when a separate specification would provide little additional value.

Every class subject to dedicated unit testing must have a corresponding specification, including reusable utility classes and template classes belonging to the core library.
This requirement also applies to independently tested functions and other reusable components, even when they are not represented by classes.
The specification defines the expected behavior and provides the basis for verification. Tests must verify documented requirements rather than merely reproduce or confirm the behavior of the current implementation.
Closely related supporting components may share a specification, provided that their individual responsibilities, contracts, and verification objectives are clearly documented.

### Naming conventions

Names should reflect the mathematical meaning, purpose and responsibility of the entities they represent.

- Use PascalCase for class and type names.
- Use camelCase for functions, member functions and local variables.
- Prefix non-static data member names with `m_`.
- Preserve established abbreviations consistently, such as `SpinID`, `PermID` and `PatchID`.
- Use lowercase names for library header files.
- Name test source files using the `test_` prefix followed by the corresponding header's basename, preserving its spelling.
- Prefer descriptive names over unnecessary abbreviations, while allowing conventional mathematical symbols in clearly defined mathematical contexts.

Naming consistency should improve readability and discoverability rather than impose unnecessary restrictions on mathematical notation.

### Mathematical notation and operator semantics

Mathematical notation and its corresponding implementation should follow consistent conventions throughout the project.

The multiplication operator (`*`), when representing function composition, follows the mathematical convention that the right-hand operand is applied first:

- `f * g` denotes the composition of `f` and `g`.
- `(f * g)(x) = f(g(x))`.
- `f * S` denotes the image of the set `S` under the mapping `f`.

This convention applies consistently to rotations, permutations and other mathematical transformations throughout CubeX.

Operator overloading should reflect the underlying mathematical semantics rather than merely provide syntactic convenience.

Mathematical value types should follow these principles:

- Prefer non-mutating operations that return new values.
- Preserve the mathematical properties of the represented operations.
- Introduce mutating alternatives only when justified by a concrete requirement.
- Document operator semantics whenever their interpretation is not immediately evident.

Mathematical notation, implementation and verification should use the same composition convention. Any conversion between different external conventions must be explicit.

Detailed mathematical definitions, derivations and proofs belong in the dedicated mathematical documentation.

### Code clarity and safety

Code should prioritize clarity, correctness and maintainability over syntactic brevity.

- Prefer explicit and easily understandable expressions over unnecessarily compact constructions.
- Separate side effects from value computations when combining them would obscure the intent of the code.
- Decompose complex logical expressions into descriptively named `const bool` variables when this improves readability.
- Prefer `const` for local variables that are not intended to change.
- Use `constexpr` where compile-time evaluation is meaningful and supported.
- Use `[[nodiscard]]` when discarding a return value is likely to indicate a programming error.
- Declare functions `noexcept` only when their non-throwing behavior can be guaranteed.
- Prefer a single return point when it improves readability, reasoning or debugging, without treating it as an absolute requirement.
- Make function preconditions explicit and use assertions where appropriate to detect violations of internal programming contracts.

These principles should support human understanding rather than enforce mechanical coding patterns. Exceptions are acceptable when they provide a clear improvement in readability or correctness.

### Test evaluation and diagnostics

Tests should provide meaningful diagnostic information in addition to determining whether an implementation satisfies its requirements.

- Evaluate independent checks even if a previous check has failed.
- Avoid unintended short-circuit evaluation when combining independent test results.
- Execute dependent checks only when their required preconditions have been verified.
- Report individual failures with sufficient context to identify and reproduce the problem.
- Include relevant input values, expected results and actual results in diagnostic messages.
- Keep test evaluation, diagnostic reporting and result aggregation logically distinct.
- Ensure that runtime verification remains active in both Debug and Release configurations.
- Return a non-zero exit status if any required verification fails.

Compile-time verification using `static_assert` should complement runtime testing where appropriate.

The objective is to maximize useful diagnostic information without compromising the safety or correctness of the test execution itself.

### Verification strategy and test coverage

Verification should establish confidence in the correctness of an implementation through systematic, reproducible and mathematically justified testing.

- Derive test cases from documented requirements, mathematical properties and public interface contracts.
- Prefer independent reference implementations that use different algorithms or mathematical formulations from the production implementation.
- Avoid relying exclusively on round-trip tests, as complementary implementation errors may remain undetected.
- Use exhaustive verification when the size of the input or state space makes it computationally practical.
- Use targeted test cases and reproducible sampling when exhaustive verification is impractical.
- Include boundary cases, identity elements, empty states and other mathematically significant special cases.
- Verify mathematical invariants and algebraic properties wherever applicable.
- Distinguish component tests from integration tests. Verify both individual components and their interactions.
- Preserve existing verification tests when refactoring or optimizing an implementation.
- Keep verification independent of the production implementation wherever reasonably possible.

The scope and computational cost of verification should be proportional to the complexity, risks and responsibilities of the component under test.

Test coverage metrics are useful indicators, but high coverage alone does not establish correctness.

Mathematical proofs and computational verification complement each other: proofs establish the correctness of the mathematical model, while tests provide evidence that the implementation conforms to that model.

## Documentation

Write documentation and commit messages in English. Explain mathematical concepts, invariants, design rationale and cross-module relationships in Markdown. Keep header comments concise and focused on non-obvious contracts. Prefer readable implementations over comments explaining individual implementation steps.

Maintain this document as the methodological reference and the [Development handbook](development_howto.md) as the operational reference. Avoid duplicating instructions between them.
