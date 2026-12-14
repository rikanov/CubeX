# BitSet

## Purpose

The `BitSet<Type>` class represents a finite set of non-negative integer indices using the bits of a fixed-width unsigned integer.

It provides a compact, reusable representation of finite sets, together with membership queries, cardinality, ranking, element extraction, and set mapping operations.

The class belongs to the core library and is independent of the algebraic and spatial models of CubeX.

## Responsibilities

- Represent finite sets as integer bit masks.
- Provide membership and cardinality queries.
- Determine the rank of an index within a set.
- Evaluate lower and upper bounds.
- Insert and remove elements.
- Extract elements in ascending order.
- Construct the image of a set under a mapping.
- Provide direct access to the underlying integer representation.

## Mathematical foundations

Let `n` denote the capacity of a `BitSet` specialization.

The underlying domain is:

```
G_n = {0, 1, ..., n - 1}
```

Every `BitSet` represents a subset `S` of this domain.

The integer representation of `S` is:

```
mask(S) = sum(2^i for i in S)
```

This representation establishes a bijection between the subsets of `G_n` and the unsigned integers representable using `n` bits.

The cardinality of a set is equal to the number of set bits in its integer representation.

The rank of an index `i` is defined as:

```
rank_S(i) = |{j in S : j < i}|
```

The index does not need to belong to the set.

For a mapping `f` from `S` into `G_n`, the image of `S` is:

```
f(S) = {f(i) : i in S}
```

The mapping need not be injective. Consequently, the cardinality of the image may be smaller than that of the original set.

## Representation

The template parameter `Type` must be one of the following types:

| Type | Capacity |
|---|---:|
| `std::uint16_t` | 16 |
| `std::uint32_t` | 32 |
| `std::uint64_t` | 64 |

Unsupported types are rejected at compile time.

The class stores a single data member of type `Type`.

Every possible value of the underlying integer represents a valid set. No additional representation state is required.

## Public interface

The declarations below omit `[[nodiscard]]` attributes for readability.

### Capacity

```cpp
static constexpr std::size_t Capacity;
```

The maximum number of distinct elements that the set can contain.

Valid element indices range from zero to `Capacity - 1`.

### Construction

```cpp
constexpr BitSet() noexcept;
constexpr BitSet(Type data) noexcept;
constexpr BitSet(
    std::initializer_list<std::size_t> bits
) noexcept;
```

The default constructor creates an empty set.

The integer-based constructor interprets its argument as a bit mask.

The initializer-list constructor interprets its arguments as individual element indices. Duplicate indices have no effect on the resulting set.

For example:

```cpp
BitSet<std::uint16_t> a(5);
BitSet<std::uint16_t> b{0, 2};
BitSet<std::uint16_t> c{5};
```

Both `a` and `b` represent the set `{0, 2}`, whereas `c` represents the singleton set `{5}`.

Parentheses and braces therefore have different meanings when constructing a set from a single integer.

### Integer conversions

```cpp
constexpr operator Type&() noexcept;
constexpr operator const Type&() const noexcept;
```

These implicit conversion operators provide reference access to the underlying integer representation.

The non-const conversion allows the representation to be modified directly.

The const conversion provides read-only access.

Integer operations may be performed through these conversions. The class does not define dedicated bitwise set operators.

### Membership and cardinality

```cpp
constexpr bool empty() const noexcept;
constexpr int count() const noexcept;
constexpr bool contains(std::size_t bit) const noexcept;
```

- `empty()` determines whether the set contains no elements.
- `count()` returns the cardinality of the set.
- `contains(bit)` determines whether the specified index belongs to the set.

These operations do not modify the set.

### Ranking

```cpp
constexpr int rank(std::size_t bit) const noexcept;
```

Returns the number of elements strictly smaller than the supplied index.

For example, given the set `{2, 5, 9}`:

| Index | Rank |
|---:|---:|
| 0 | 0 |
| 2 | 0 |
| 3 | 1 |
| 5 | 1 |
| 9 | 2 |
| 10 | 3 |

If the supplied index belongs to the set, its rank corresponds to its zero-based position in the ascending enumeration of the set.

### Bound queries

```cpp
constexpr bool isLowBound(std::uint8_t id) const noexcept;
constexpr bool isHighBound(std::uint8_t id) const noexcept;
```

The `isLowBound()` function determines whether every element is greater than or equal to the supplied bound.

The `isHighBound()` function determines whether every element is less than or equal to the supplied bound.

Both functions return `true` for an empty set.

Unlike element-index operations, bound queries accept values outside the element domain, provided that they are representable by `std::uint8_t`.

### Element insertion and removal

```cpp
constexpr void add(std::size_t bit) noexcept;
constexpr void remove(std::size_t bit) noexcept;
```

The `add()` function inserts the specified element.

The `remove()` function removes the specified element.

Both operations modify the current set.

Insertion of an existing element and removal of an absent element leave the set unchanged. Both operations are idempotent.

### Element extraction

```cpp
constexpr std::uint8_t pop() noexcept;
constexpr bool operator>>(std::uint8_t& next) noexcept;
```

The `pop()` function removes and returns the smallest element of a non-empty set.

The extraction operator performs the same operation when the set is non-empty and returns `true`.

When the set is empty, the extraction operator returns `false` without modifying its output argument.

Repeated extraction enumerates the elements in strictly ascending order and consumes the set.

For example:

```cpp
BitSet<std::uint32_t> remaining{2, 5, 9};

std::uint8_t id;
while (remaining >> id)
{
    // Process the extracted element.
}
```

After the loop, `remaining` is empty.

A copy of the original set may be used when its contents must be preserved.

### Set mapping

```cpp
template <typename F>
    requires std::invocable<F&, int> &&
             std::same_as<std::invoke_result_t<F&, int>, int>
constexpr BitSet map(F func) const;

template <typename F>
    requires std::invocable<F&, int> &&
             std::same_as<std::invoke_result_t<F&, int>, int>
friend constexpr BitSet operator*(F func, const BitSet& set);
```

The `map()` function constructs the image of the set under the supplied callable.

The callable must be invocable with an `int` argument and must return exactly `int`.

The callable is invoked once for each element, in ascending element order.

Each returned index must belong to the element domain of the set.

Duplicate mapped indices are represented only once in the result. An empty source set produces an empty result without invoking the callable.

The mapping operation does not consume or directly modify the source set.

The multiplication operator provides equivalent mapping semantics:

```cpp
func * set
```

corresponds to:

```cpp
set.map(func)
```

This notation follows the mathematical convention established in the development guidelines:

```
f * S = f(S)
```

For example:

```cpp
const BitSet<std::uint32_t> source{2, 5, 9};

const auto parity = [](int i) -> int
{
    return i % 2;
};

const auto result = parity * source;
```

The resulting set contains `{0, 1}`.

Mapping operations are not declared `noexcept`, since the supplied callable may throw an exception.

### Stream output

```cpp
template <typename Type>
std::ostream& operator<<(
    std::ostream& os,
    const BitSet<Type>& bits
);
```

Writes the underlying unsigned integer representation to the stream.

The output follows the stream's integer formatting settings. It is not a textual enumeration of the set elements.

## Invariants

Every valid `BitSet` object satisfies the following invariants:

- Its underlying type is one of the three supported unsigned integer types.
- Every element belongs to the fixed element domain.
- Each element is represented by exactly one bit.
- Duplicate elements cannot exist.
- The cardinality is between zero and `Capacity`, inclusive.
- Every possible underlying integer value represents a valid set.

## Preconditions and postconditions

### Preconditions

- Every index supplied to the initializer-list constructor, `contains()`, `rank()`, `add()`, or `remove()` must be smaller than `Capacity`.
- The set must be non-empty before calling `pop()`.
- Every index returned by a mapping callable must be non-negative and smaller than `Capacity`.
- The mapping callable must satisfy the compile-time constraints of the mapping interface.

Element-domain and non-empty-set preconditions are checked using assertions.

Violating these preconditions is outside the class contract. Assertions do not constitute release-mode input validation.

### Postconditions

- Default construction produces an empty set.
- Integer-based construction preserves the supplied bit mask.
- Insertion ensures that the specified element belongs to the set.
- Removal ensures that the specified element does not belong to the set.
- Successful extraction removes exactly one element and decreases cardinality by one.
- Unsuccessful extraction leaves both the set and the output argument unchanged.
- Mapping produces a valid set containing exactly the mapped indices.
- Membership, cardinality, ranking, and bound queries leave the set unchanged.

## Design decisions

### Fixed-width integer representation

A single unsigned integer provides a compact representation without dynamic memory allocation.
The supported capacities are sufficient for the currently required finite-set operations in CubeX.

### Direct integer interoperability

Implicit reference conversions allow `BitSet` to participate in ordinary integer operations and interact with existing integer-based representations.
Direct modification of the underlying integer cannot invalidate the representation, since every bit pattern corresponds to a valid set.

### Ascending extraction

Extracting the smallest element provides a deterministic enumeration order.
The extraction operator combines the availability check and element removal into a single operation, simplifying iteration over a temporary set.

### General set mapping

The mapping interface supports arbitrary valid index transformations rather than only permutations.
This allows both injective transformations, which preserve cardinality, and non-injective transformations, which may reduce it.

### Standard bit operations

The implementation uses C++20 standard bit operations, including:

- `std::popcount`
- `std::countr_zero`
- `std::bit_width`

These operations directly express the underlying bit-based algorithms.

### Compile-time evaluation

The set operations support constant evaluation through `constexpr`.

Mapping can also be evaluated at compile time when the supplied callable permits constant evaluation.
Stream output is a runtime operation.

## Verification

The implementation is verified by:

- `tests/core/test_BitSet.cpp`

Verification covers all three supported integer types.

The verification objectives include:

- Construction and integer representation.
- Initializer-list construction with duplicate indices.
- Mutable and const integer conversions.
- Membership and cardinality.
- Ranking at every valid element index.
- Lower and upper bounds across the entire `std::uint8_t` domain.
- Element insertion and removal, including idempotence.
- Ascending element extraction.
- Preservation of the output argument during unsuccessful extraction.
- Set reconstruction from individual elements.
- Injective and non-injective mappings.
- Mapping invocation order and invocation count.
- Preservation of the source set during mapping.
- Equivalence of the mapping function and multiplication operator.
- Stream output.

Compile-time checks verify basic operations for every supported integer type.

Runtime verification includes empty and full sets, all singleton sets, and their complements.
All 65,536 possible masks are exhaustively verified for the 16-bit specialization.
The 32-bit and 64-bit specializations are additionally verified using 4,096 pseudorandom masks each, generated with a fixed seed.
Expected results are derived from direct integer bit operations and ascending index enumeration, independently of the corresponding `BitSet` operations.
The verification is exhaustive for the 16-bit mask domain and uses targeted and reproducible sampling for the larger mask domains.
