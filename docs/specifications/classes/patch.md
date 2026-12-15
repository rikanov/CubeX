# Patch

## Purpose

The `Patch` class represents an ordered sequence of at most five distinct cube orientations.

It provides a compact representation, dense state indexing, and partial rotation operations for small groups of orientations.
The class is independent of cube dimensions, spatial positions, and orbit geometry.

## Responsibilities

- Represent ordered sequences of distinct orientations.
- Encode and decode orientation sequences.
- Provide access to the orientation set and its permutation identifier.
- Assign a unique dense state index within each element count.
- Apply rotations to selected orientations while preserving sequence order.

## Mathematical foundations

The mathematical foundations of the class are established in [Mathematical Foundations of CubeX](../../mathematics/mathematics.pdf), including:

- Combinatorial ranking.
- Permutation ranking.
- Patch representation and dense state indexing.
- Partial rotation and its algebraic properties.

Due to the large number of possible states and transformations, the correctness of the underlying mathematical constructions must be established through rigorous mathematical proofs.

Testing verifies the implementation against the established mathematical model and documented contracts. It does not replace mathematical proof.

## Representation

A `Patch` stores its complete state in a single `uint32_t` data member.

| Bits | Representation |
|---|---|
| 0–23 | Orientation set (`SpinSet`) |
| 24–31 | Permutation identifier (`PermID`) |

The orientation set determines which orientations are present.
The permutation identifier determines their order relative to the ascending enumeration of the orientation identifiers.
Together, these values uniquely determine the represented sequence.

The maximum element count is five.

## Public interface

All public operations support constant evaluation and are declared `noexcept`.
The declarations below omit `[[nodiscard]]` attributes for readability.

### Capacity

```cpp
static constexpr int Capacity = 5;
```

The maximum number of orientations that a `Patch` can represent.

### Construction

```cpp
constexpr Patch() noexcept;
constexpr Patch( SpinSet spins, PermID permID = 0 ) noexcept;
constexpr explicit Patch( std::span<const Spin> spins ) noexcept;
```

The default constructor creates an empty patch.

The set-and-permutation constructor creates a patch from its encoded representation. The default permutation identifier represents ascending orientation order.

The sequence-based constructor encodes the supplied orientations while preserving their original order.

### State queries

```cpp
constexpr SpinSet spinSet() const noexcept;
constexpr PermID permID() const noexcept;
constexpr int count() const noexcept;
constexpr bool empty() const noexcept;
```

- `spinSet()` returns the orientation set.
- `permID()` returns the permutation identifier.
- `count()` returns the number of orientations.
- `empty()` determines whether the patch contains no orientations.

### Decoding

```cpp
constexpr void decode( std::span<Spin> spins ) const noexcept;
```

Writes the represented orientation sequence into the supplied output range, preserving its original order.
The output range must contain exactly `count()` elements.
The patch remains unchanged.

### Rotation

```cpp
constexpr Patch rotate( SpinSet ss, Spin spin ) const noexcept;
```

Returns a new patch in which every orientation selected by the supplied mask is transformed by left composition with `spin`.

For each orientation `s` in the represented sequence:

- If `s` belongs to the supplied mask, it is replaced by `spin * s`.
- Otherwise, it remains unchanged.

The relative sequence positions and element count are preserved.
The resulting orientations must remain distinct.
The original patch remains unchanged.
The supplied mask does not need to be invariant under the rotation, provided that the transformation is valid for the particular patch.

### Dense state indexing

```cpp
constexpr PatchID id() const noexcept;
```

Returns a dense, zero-based index within the state space corresponding to the current element count.

| Element count | Number of states |
|---:|---:|
| 0 | 1 |
| 1 | 24 |
| 2 | 552 |
| 3 | 12,144 |
| 4 | 255,024 |
| 5 | 5,100,480 |

For a fixed element count, every valid patch has a unique identifier, and every identifier within the corresponding range represents a valid patch.

Identifiers are not globally unique across different element counts.

The pair `(count(), id())` uniquely identifies a patch.

The empty patch has identifier zero. A singleton patch has the same identifier as its contained orientation.

### Equality

```cpp
constexpr bool operator==( const Patch& ) const noexcept;
```

Two patches are equal if and only if they represent the same ordered orientation sequence.

Equality is determined directly from their packed representations.

## Invariants

Every valid `Patch` object satisfies the following invariants:

- The element count is between zero and `Capacity`, inclusive.
- Every represented orientation identifier belongs to `[0, 23]`.
- All represented orientations are distinct.
- The permutation identifier is smaller than `factorial(count())`.
- The packed representation uniquely determines the ordered sequence.
- An empty patch has a zero-valued packed representation.

## Preconditions and postconditions

### Preconditions

- An orientation set supplied to the constructor must contain only valid orientation bits and at most `Capacity` elements.
- A supplied permutation identifier must be smaller than the factorial of the element count.
- A supplied orientation sequence must contain at most `Capacity` distinct valid orientations.
- The decoding output range must contain exactly `count()` elements.
- A rotation mask must contain only valid orientation bits.
- The rotation must not introduce duplicate orientations.

These preconditions are checked using assertions. Violating them is outside the class contract.

Assertions do not constitute release-mode input validation.

### Postconditions

- Every valid construction produces a valid patch.
- Encoding and decoding preserve the represented sequence.
- Rotation preserves element count and sequence positions.
- Unselected orientations remain unchanged during rotation.
- Identity rotations and empty rotation masks leave the represented sequence unchanged.
- Dense state identifiers belong to the range associated with the current element count.
- All non-mutating operations preserve the original patch.

## Design decisions

### Compact representation

The orientation set and permutation identifier are stored together in a single 32-bit integer.
This representation supports efficient set-based operations while preserving sequence order without dynamic memory allocation.

### Separation of algebra and geometry

A `Patch` represents orientations rather than spatial positions.

It does not enforce geometric compatibility, orbit membership, or the physical validity of a cube configuration.
The interpretation of orientations as spatial positions belongs to the spatial model.

### Dense indexing

The packed representation and dense state identifier serve different purposes.
The packed representation supports algebraic manipulation, while dense indexing allows direct access to state-indexed data structures without unused entries within a fixed-cardinality state space.

### Non-mutating transformations

Rotation returns a new value rather than modifying the original patch.
This follows the mathematical value semantics established in the development guidelines.

## Verification

The implementation is verified by:

- `tests/simplex/test_patch.cpp`
- `tests/spatial/test_patch_rotation.cpp`

### Representation and indexing

Verification covers:

- Construction and packed representation.
- Encoding and decoding.
- Equality and state queries.
- Empty and singleton patches.
- Dense identifier range, uniqueness, and complete coverage.
- Expected state counts.
- Representation size.

All 5,368,225 valid patches across the six supported element counts are exhaustively enumerated using independent subset and permutation enumeration.

### Rotation

Verification covers:

- Agreement with an independent orientation transformation.
- Preservation of element count and sequence positions.
- Preservation of the original patch.
- Agreement between repeated rotations and directly composed rotations.
- Quarter-turn periodicity.
- Identity rotations and empty rotation masks.

The tests cover all supported cube dimensions from 2 to 7, all spatial orbits, all positive coordinate axes, and all individual layers.
All supported element counts and feasible affected-element counts are included, together with full-mask cases and reproducible pseudorandom samples.
Rotation verification uses targeted coverage and reproducible sampling rather than exhaustive enumeration of all possible patch transformations.
