# Spin

## Purpose

The `Spin` class represents an element of the rotational symmetry group of a cube.

It provides a compact, dimension-independent representation of the 24 possible orientations of a simplex, together with the algebraic operations required to manipulate these orientations.

## Responsibilities

- Represent individual orientations using unique numerical identifiers.
- Construct orientations from axis-aligned rotations.
- Compose and invert orientations.
- Perform conjugation.
- Transform directed axes between reference frames.
- Identify rotations about coordinate axes.
- Provide human-readable orientation representations.

The class is independent of cube dimensions, spatial positions, layers, and puzzle-solving strategies.

## Mathematical foundations

The rotational symmetry group of a cube consists of 24 elements and is isomorphic to the symmetric group \(S_4\).

Each orientation can be represented by an orientation-preserving signed permutation of the three coordinate axes.

CubeX establishes a fixed bijection between these orientations and the integer identifiers in the range `[0, 23]`.

Identifier `0` represents the identity orientation.

Composition follows the mathematical convention established in the development guidelines:

```text
(p * q)(x) = p(q(x))
```

The right-hand operand is applied first.

Further mathematical background is provided in [Mathematical Foundations of CubeX](../../mathematics/mathematics.pdf).

## Representation

A `Spin` object stores its orientation identifier in a single `uint8_t` data member.

Only 24 of the 256 representable values are valid orientation identifiers.

The identifier is sufficient to determine the complete orientation and all associated algebraic operations.

The underlying signed permutation representation is provided by `Perm3`.

## Public interface

### Construction

```cpp
constexpr Spin();
constexpr explicit Spin(int cid);
constexpr Spin(Axis axis, Turn turn);
```

The default constructor creates the identity orientation.

The identifier-based constructor creates the orientation associated with the supplied identifier.

The axis-and-turn constructor creates a rotation about a directed coordinate axis. A negative axis reverses the direction of the turn.

A zero axis or a zero turn produces the identity orientation.

### Identification and equality

```cpp
constexpr uint8_t id() const;
constexpr bool operator==(Spin spin) const;
```

The `id()` function returns the numerical orientation identifier.

Two `Spin` objects are equal if and only if their identifiers are equal.

### Composition

```cpp
constexpr Spin operator*(const Spin& spin) const;
constexpr void operator*=(const Spin& spin);
```

The multiplication operator returns the composition of two orientations without modifying either operand.

The compound multiplication operator replaces the current orientation with the composition.

For orientations `p` and `q`:

```text
p *= q
```

is equivalent to:

```text
p = p * q
```

### Inversion

```cpp
constexpr Spin inv() const;
```

Returns the inverse orientation.

For every valid orientation `p`:

```text
p * p.inv() = identity
p.inv() * p = identity
```

The original orientation remains unchanged.

### Conjugation

```cpp
constexpr Spin operator|(const Spin& spin) const;
```

The conjugation operator is defined by:

```text
p | q = q.inv() * p * q
```

Conjugation expresses an orientation transformation relative to another reference frame.

For a fixed orientation `r`, conjugation preserves composition:

```text
(p * q) | r = (p | r) * (q | r)
```

Consequently, conjugation defines an automorphism of the rotational symmetry group.

### Axis transformations

```cpp
constexpr Axis what(Axis axis) const;
constexpr Axis where(Axis axis) const;
```

The `what()` function returns the image of the supplied directed axis under the represented orientation.

The `where()` function returns its image under the inverse orientation.

For every valid orientation `p` and directed axis `a`:

```text
p.where(p.what(a)) = a
p.what(p.where(a)) = a
```

Both functions preserve the zero axis.

### Rotation classification

```cpp
constexpr Axis twister() const;
constexpr Turn turn() const;
```

These functions identify orientations that can be expressed as a non-identity rotation about a single coordinate axis.

For such orientations:

- `twister()` returns the corresponding positive coordinate axis.
- `turn()` returns the associated nonzero turn.

The nine non-identity coordinate-axis rotations have a unique classification.

For the identity orientation and orientations that cannot be expressed as a single coordinate-axis rotation, both functions return their respective zero values.

These functions do not provide a general axis-angle decomposition of arbitrary cube orientations.

### Textual representation

```cpp
std::string str() const;

std::ostream& operator<<(std::ostream&, const Spin&);
```

The textual representation consists of three facet characters followed by the numerical orientation identifier in parentheses.

The facet characters correspond to the images of the negative X, Y, and Z axes, respectively.

For example, the identity orientation is represented as:

```text
RUF( 0)
```

The stream insertion operator writes the same representation as `str()`.

## Invariants

Every valid `Spin` object satisfies the following invariants:

- Its identifier belongs to the range `[0, 23]`.
- Its identifier determines exactly one orientation.
- Its represented transformation preserves orientation.
- Composition and inversion produce valid orientations.

The identity orientation is represented consistently by identifier `0`.

## Preconditions and postconditions

### Preconditions

- An identifier supplied to the explicit constructor must belong to `[0, 23]`.
- An axis supplied to an axis-dependent operation must belong to `[-3, 3]`.
- All orientation operands must represent valid orientations.

The identifier-based constructor checks its precondition using `assert`.

Invalid inputs are outside the class contract. Assertions do not constitute release-mode input validation.

### Postconditions

- Every valid construction produces a valid orientation.
- Composition, inversion, and conjugation preserve the orientation domain.
- Non-mutating operations leave their operands unchanged.
- Compound multiplication replaces the current orientation with the corresponding composition.
- Axis transformations produce valid directed axes.

## Implementation support: SpinLookUp

The `SpinLookUp` class provides precomputed algebraic operations for `Spin`.

It contains:

- A 24-by-24 composition table.
- An inverse table containing 24 entries.
- A coordinate-axis rotation table.
- Rotation classification tables.

The composition table is generated from the underlying `Perm3` representation.

Inverse identifiers are determined during composition-table construction by identifying products that yield the identity orientation.

Coordinate-axis rotations are represented by a fixed table. Negative axes are handled by reversing the corresponding turn.

The classification tables associate the nine non-identity coordinate-axis rotations with their positive axes and corresponding turns.

`Spin` owns a shared `static constexpr` lookup object. Consequently, table construction is performed at compile time, and individual `Spin` objects do not contain their own lookup tables.

## Design decisions

### Compact value representation

Storing only an orientation identifier avoids redundant representation of signed permutations in individual `Spin` objects.

### Dimension independence

Orientations are algebraic objects rather than spatial positions. Their representation and operations therefore do not depend on the dimensions of a Rubik's cube.

### Precomputed algebraic operations

The finite orientation domain permits composition and inversion to be implemented through direct table access.

This avoids reconstructing and composing signed permutations for every algebraic operation.

### Compile-time evaluation

The algebraic interface supports constant evaluation through `constexpr` functions.

This allows orientation operations to participate in compile-time construction and verification of other CubeX components.

Textual representation and stream output are runtime operations.

## Verification

The implementation is verified by:

- `tests/simplex/test_spin.cpp`
- `tests/simplex/test_spin_lookup.cpp`

The tests use the reference orientation representation defined in `tests/reference_orientation.h`, independently of the production lookup-table implementation.

### Spin verification

Compile-time verification covers:

- Construction from all valid identifiers.
- Construction from all supported axis-and-turn combinations.
- Equality across all orientation pairs.
- Composition and compound composition across all orientation pairs.
- Inversion of every orientation.
- Conjugation across all orientation pairs.
- The conjugation automorphism property across all orientation triples.
- Forward and inverse axis transformations.
- Coordinate-axis rotation classification.

Runtime verification covers textual representation and stream insertion for all 24 orientations.

### SpinLookUp verification

Compile-time verification covers:

- Composition against the reference implementation.
- Left and right identity properties.
- Left and right inverse properties.
- Associativity across all orientation triples.
- All supported axis-and-turn combinations.
- Rotation classification for all orientations.

These exhaustive checks are practical because the orientation domain contains only 24 elements.

The tests establish correctness over the supported input domain. They do not establish defined behavior for inputs that violate the documented preconditions.
