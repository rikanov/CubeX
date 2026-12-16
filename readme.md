# CubeX

**An algebraic approach to Rubik's Cube solving and strategy development.**

## About

CubeX is a modern reimplementation and further development of my original computer science thesis, which explored algorithmic approaches to solving Rubik's cubes and generating custom solving strategies.

Rather than providing another conventional Rubik's Cube solver, CubeX aims to establish a mathematically grounded framework in which solving problems, algorithms, and strategies can be defined, combined, and explored programmatically.

## Project Goals

- Support NxNxN Rubik's cubes from 2×2×2 to 7×7×7.
- Develop an efficient algebraic representation of cube states and transformations.
- Implement composable, pattern-based solvers.
- Provide a domain-specific language (DSL) for defining solving problems and generating custom strategies.
- Provide both command-line and interactive 3D interfaces.
- Investigate performance optimizations through reproducible benchmarks.

## Design Principles

- Mathematical correctness and clarity before optimization.
- Efficient data representation and hardware-aware algorithms.
- Separation of the mathematical core from user interfaces.
- Portability, maintainability, and minimal external dependencies.
- Comprehensive testing and documentation.

## Technology

- Modern C++ (C++20)
- CMake
- OpenGL and GLSL
- GLFW
- GCC and Clang
- LaTeX and TeXstudio

## AI-assisted development

CubeX is developed with the assistance of OpenAI's ChatGPT as a collaborative engineering tool.

AI assistance is used for architectural discussions, selected implementation tasks, code reviews, testing, documentation, and development infrastructure.

The original mathematical model, algorithmic concepts, and overall project direction originate from the author. All design decisions, acceptance of AI-generated contributions, and responsibility for the resulting software remain with the author.

The project emphasizes mathematical correctness, understanding of the implementation, maintainability, and automated verification, regardless of whether individual contributions are human-written or AI-assisted. The ultimate goal of CubeX is not merely to build software with AI assistance, but to develop the knowledge and skills necessary to build it independently. Time saved through delegation is reinvested in learning, understanding, and professional growth.

> Implementation can be delegated; understanding and responsibility cannot.

## License

CubeX is free and open-source software licensed under the GNU General Public License, version 3 (GPLv3).

See the [LICENSE](LICENSE) file for details.

## Project Status

CubeX is currently under active development.

The long-term objective is to deliver a complete, reliable, well-tested, and well-documented open-source framework for Rubik's Cube solving and strategy development.

### Mathematics first. Optimization second. Quality throughout.
