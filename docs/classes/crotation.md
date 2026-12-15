# CRotation

## Purpose

The `CRotation<N>` class represents an elementary single-layer rotation of an `N × N × N` cube.

It provides a compact, canonical representation of layer rotations, together with component queries, inversion, and spatial transformation of rotation descriptions.

## Responsibilities

- Represent elementary layer rotations using unique numerical identifiers.
- Normalize rotations expressed relative to negative coordinate axes.
- Provide access to rotation components.
- Determine the affected layer and associated orientation transformation.
- Construct inverse rotations.
- Transform rotation descriptions under cube orientations.

## Mathematical foundations

For each of the three coordinate axes, there are `N` layers and three non-identity turns.

Consequently, the number of distinct elementary rotations is:

```text
3 * N * 3 = 9N
```

Including the empty rotation, the representation domain contains `9N + 1` distinct values.
Reversing the direction of an axis requires both reversing the layer index and inverting the turn.
Every rotation can therefore be represented canonically relative to a positive coordinate axis.

## Representation

A `CRotation<N>` object stores a single numerical identifier of type `RotID`.
The identifier belongs to `[0, 9N]`.

Identifier zero represents the empty rotation.
For a non-empty rotation, the identifier is calculated as:

```text
id = 3N * (a - 1) + 3l + t
```

where:

- `a` is the positive coordinate axis identifier in `[1, 3]`.
- `l` is the layer index in `[0, N - 1]`.
- `t` is the nonzero turn identifier in `[1, 3]`.

The supported cube dimensions range from 2 to 7, inclusive.

## Public interface

All public operations support constant evaluation through `constexpr`.
The declarations below omit `[[nodiscard]]` attributes for readability.

### Construction

```cpp
constexpr CRotation();

constexpr explicit CRotation(RotID id);

constexpr CRotation( Axis axis, LayerID layerID, Turn turn );
```

The default constructor creates an empty rotation.

The identifier-based constructor creates the rotation corresponding to the supplied identifier.

The component-based constructor creates a rotation from a directed axis, layer index, and turn.

Negative axes are normalized by reversing the layer index and inverting the turn.
A zero turn produces the empty rotation, provided that the supplied axis and layer index are valid.

### State queries

```cpp
constexpr RotID id() const;
constexpr bool isEmpty() const;
constexpr Axis axis() const;
constexpr LayerID layerID() const;
constexpr Turn turn() const;
```

These functions return the rotation identifier and its canonical components.

For the empty rotation:

| Query | Result |
|---|---|
| `id()` | `0` |
| `isEmpty()` | `true` |
| `axis()` | `_NA` |
| `layerID()` | `0` |
| `turn()` | Zero turn |

The empty rotation does not select an actual layer.

### Layer and orientation queries

```cpp
constexpr Layers<N> layers() const;
constexpr Spin spin() const;
```

The `layers()` function returns the affected layer as a singleton layer set.

The `spin()` function returns the orientation transformation applied to affected positions.

For the empty rotation, these functions return an empty layer set and the identity orientation, respectively.

### Spatial transformation

```cpp
constexpr CRotation rotate(Spin spin) const;
```

Returns the rotation description transformed under the supplied cube orientation.
The coordinate axis is transformed according to the supplied orientation. If the resulting axis is negative, the layer index and turn are normalized accordingly.
This operation transforms the rotation description itself. It does not apply the elementary rotation to a cube configuration.
For a rotation `r` and orientations `s` and `t`:

```cpp
r.rotate(s).rotate(t) == r.rotate(t * s)
```

The empty rotation remains empty under every spatial transformation.

### Inversion

```cpp
constexpr CRotation inv() const;
```

Returns the inverse elementary rotation.

The affected layer remains unchanged, while the turn is inverted.

The inverse of the empty rotation is the empty rotation.

### Equality

```cpp
constexpr bool operator==( const CRotation& ) const;
```

Two rotations are equal if and only if their canonical identifiers are equal.

## Invariants

- The cube dimension belongs to `[2, 7]`.
- The rotation identifier belongs to `[0, 9N]`.
- Identifier zero represents the empty rotation.
- Every non-empty rotation has a positive coordinate axis, a valid layer index, and a nonzero turn.
- Equivalent positive-axis and negative-axis descriptions have identical identifiers.
- Every valid identifier determines exactly one canonical rotation.

## Preconditions and postconditions

### Constructor argument validation

The identifier-based constructor throws `std::out_of_range` if the supplied identifier exceeds `9N`.
The component-based constructor throws `std::invalid_argument` if:

- The axis is zero or outside the supported directed-axis domain.
- The layer index is greater than or equal to `N`.

Axis and layer validation also applies when the supplied turn is zero.

These checks remain active in release builds.

### Preconditions

- A supplied `Turn` must satisfy its own class contract.
- A supplied `Spin` must represent a valid orientation.

### Postconditions

- Successful construction produces a valid canonical rotation.
- Spatial transformation preserves representation validity.
- Inversion preserves the affected layer.
- Double inversion restores the original rotation.
- Spatial transformations preserve the empty rotation.
- All non-mutating operations preserve their operands.

## Design decisions

### Canonical representation

Equivalent descriptions relative to opposite axis directions are normalized to a single representation.

### Dense rotation identifiers

All elementary rotations and the empty rotation are represented by consecutive identifiers.
This permits direct enumeration and indexing without additional translation tables.

### Separation of rotation description and execution

The class describes an elementary rotation but does not modify cube positions or configurations.
Execution belongs to the components that consume the rotation description.

### Non-mutating transformations

Spatial transformation and inversion return new rotation descriptions.

## Verification

The implementation is verified by:

- `tests/spatial/test_crotation.cpp`

Verification covers all supported cube dimensions.

The verification objectives include:

- Construction and component queries.
- Canonical identifier encoding and decoding.
- Empty rotation semantics.
- Equivalence of positive-axis and negative-axis descriptions.
- Affected layer and orientation queries.
- Inversion and double inversion.
- Spatial transformations against an independent reference implementation.
- Composition of spatial transformations.
- Preservation of the original rotation.
- Exception types for invalid identifiers, axes, and layer indices.

All valid rotation identifiers and all 24 orientations are exhaustively verified, including all pairs of applied orientations for the composition property.
Verification combines compile-time assertions with exhaustive runtime checks over the valid rotation domain and dedicated invalid-argument tests.
