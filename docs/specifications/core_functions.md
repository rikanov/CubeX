# Core functions

## Purpose

The core library provides reusable mathematical functions independent of the algebraic and spatial models of CubeX.

All functions documented here support compile-time evaluation and are declared `noexcept`.

## Basic integer functions

Header: `lib/core/base.h`

### iabs

```cpp
[[nodiscard]] constexpr int iabs( int x ) noexcept;
```

Returns the absolute value of the supplied integer.

This function was introduced to ensure portable compile-time evaluation under C++20.
The standard library function std::abs() could not be used in constant expressions with the Clang toolchain.

**Precondition:** The absolute value of `x` must be representable as `int`.

**Postconditions:**

- The result is non-negative.
- Non-negative arguments are returned unchanged.
- Negative arguments are returned with their sign reversed.

### isgn

```cpp
template <std::integral Type>
[[nodiscard]] constexpr int isgn( Type x ) noexcept;
```

Returns the sign of the supplied integral value.

| Argument | Result |
|---|---:|
| Negative | -1 |
| Zero | 0 |
| Positive | 1 |

Both signed and unsigned integral types are supported.

The function is defined for the entire value domain of each supported type.

### pow24

```cpp
[[nodiscard]] constexpr std::size_t pow24( int pow ) noexcept;
```

Returns 24 raised to the supplied integer exponent.

**Precondition:** The exponent must belong to `[0, 6]`.

**Postcondition:** The result is exactly `24` raised to the supplied exponent.

The function uses a constant lookup table containing all seven supported values.

### Verification

Test file: `tests/core/test_base.cpp`

- Absolute values for integers from -3 to 3.
- Sign determination for signed and unsigned integer types.
- All seven supported powers of 24 against independently calculated values.

Verification is performed at compile time using `static_assert`.

## Factorial and permutation ranking

Header: `lib/core/factorial.h`

The mathematical foundations are established in [Mathematical Foundations of CubeX](../mathematics/mathematics.pdf).

### factorial

```cpp
[[nodiscard]] constexpr std::uint32_t factorial( int n ) noexcept;
```

Returns the factorial of the supplied non-negative integer.

**Precondition:** `n` must belong to `[0, 12]`.

**Postconditions:**

- The result is exactly `n!`.
- The factorial of zero is one.

The upper bound is determined by the numerical capacity of `std::uint32_t`: `12!` is representable, whereas `13!` is not.

The function uses the compile-time generated `FactorialLookUp` table.

### encodePermutation

```cpp
[[nodiscard]] constexpr std::uint32_t encodePermutation( std::span<const int> permutation ) noexcept;
```

Returns the zero-based lexicographic rank of a permutation.

Let `n` denote the size of the supplied range.

**Preconditions:**

- `n` must not exceed 12.
- Every integer in `[0, n)` must occur exactly once.

**Postconditions:**

- The result belongs to `[0, n! - 1]`.
- Distinct permutations of the same size have distinct ranks.
- Lexicographic ordering is preserved by the ranking function.
- The identity permutation has rank zero.
- The reversed identity permutation has rank `n! - 1`.
- The empty permutation has rank zero.
- The supplied permutation remains unchanged.

### decodePermutation

```cpp
constexpr void decodePermutation( std::uint32_t code, std::span<int> permutation ) noexcept;
```

Reconstructs a permutation from its zero-based lexicographic rank.

The size of the output range determines the permutation size `n`.

**Preconditions:**

- `n` must not exceed 12.
- `code` must be smaller than `n!`.

**Postconditions:**

- Every integer in `[0, n)` occurs exactly once in the output range.
- Encoding the resulting permutation produces the original rank.
- All elements of the output range are assigned.
- An empty output range is valid when the supplied rank is zero.

### Verification

Test file: `tests/core/test_factorial.cpp`

- All supported factorial values.
- Known permutation ranks.
- Empty permutation handling.
- Lexicographic ranking and reconstruction.
- Exhaustive enumeration of permutations of sizes 0 through 9.
- Permutation validity and round-trip consistency.
- Boundary ranks for permutation sizes 10 through 12.
- Agreement with an independent inversion-counting reference implementation.

For each permutation size from 10 through 12, verification includes the two boundary ranks and 10,000 reproducibly generated pseudorandom ranks.

Verification combines compile-time assertions with runtime tests.

## Binomial coefficients

Header: `lib/core/binom.h`

The mathematical foundations are established in [Mathematical Foundations of CubeX](../mathematics/mathematics.pdf).

### binom

```cpp
[[nodiscard]] constexpr std::uint32_t binom( int n, int k ) noexcept;
```

Returns the number of distinct `k`-element subsets of an `n`-element set.

**Preconditions:**

- `n` must belong to `[0, 24]`.
- `k` must belong to `[0, 5]`.

**Postconditions:**

- The result is exactly the corresponding binomial coefficient.
- The result is zero when `k` exceeds `n`.
- The result is one when `k` is zero.

The function uses the compile-time generated `BinomLookUp` table, constructed using Pascal's recurrence.

### Verification

Test file: `tests/core/test_binom.cpp`

All 150 supported argument pairs are exhaustively verified against an independent multiplicative reference implementation.

Verification is performed both at compile time and at runtime.

## Contract enforcement

Argument-domain preconditions for `pow24`, `factorial`, `encodePermutation`, `decodePermutation`, and `binom` are checked using assertions.

The representability precondition of `iabs` is not explicitly checked.

Violating a precondition is outside the documented function contract. Assertions do not constitute release-mode input validation.

## Design decisions

- Mathematical functions are independent of cube dimensions and spatial representations.
- Fixed numerical domains permit exact integer arithmetic.
- Constant lookup tables provide direct access to precomputed mathematical values.
- Permutation encoding and decoding use non-owning ranges through `std::span`.
- No dynamic memory allocation is required.
- Mathematical proofs establish the correctness of the underlying constructions, while tests verify their implementation.
