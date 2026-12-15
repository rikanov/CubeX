
# CPosition

## Purpose

The `CPosition<N>` class represents a spatial position together with an associated orientation state within an `N × N × N` cube.

It provides position identification, layer membership queries, and spatial transformations.

## Responsibilities

- Represent a spatial position and its associated orientation.
- Identify the layers containing the position.
- Apply unrestricted spatial rotations.
- Apply conditional single-layer rotations.
- Preserve consistency between spatial and orientation transformations.

## Mathematical foundations

The spatial domain consists of all integer coordinate triples `(x, y, z)` with coordinates in the range `[0, N - 1]`.
Each position is assigned a unique identifier:

```text
id = x + N * y + N * N * z
```

Every position belongs to exactly three layers, one along each coordinate axis.
A spatial rotation transforms both the position and its associated orientation. The orientation state is transformed by left composition with the applied rotation.

## Representation

A `CPosition<N>` object stores two independent values:

- A position identifier of type `PosID`.
- An orientation state of type `Spin`.

The position identifier determines the spatial location, while the orientation state describes the associated orientation.
The supported cube dimensions range from 2 to 7, inclusive.
Both surface and interior positions are represented.

## Public interface

All public operations support constant evaluation through `constexpr`.
The declarations below omit `[[nodiscard]]` attributes for readability.

### Construction

```cpp
constexpr CPosition();

constexpr explicit CPosition( PosID id, Spin spin = Spin() );
```

The default constructor creates position zero with the identity orientation.

The explicit constructor creates a position with the supplied identifier and orientation state.

### State queries

```cpp
constexpr PosID id() const;
constexpr Spin state() const;
constexpr Layers<N> layers() const;
```

- `id()` returns the spatial position identifier.
- `state()` returns the associated orientation.
- `layers()` returns the three layers containing the position.

Layer membership depends exclusively on the spatial position, not on its orientation state.

### Unrestricted rotation

```cpp
constexpr CPosition rotate(Spin spin) const;
```

Returns a new position obtained by applying the supplied orientation to the spatial location.

The associated orientation state is transformed according to:

```text
newState = spin * state()
```

The original object remains unchanged.

### Conditional rotation

```cpp
constexpr CPosition rotate( const CRotation<N>& rot ) const;
```

Applies the rotation if the position belongs to the layer selected by `rot`.
If the position is affected, both its spatial location and orientation state are transformed.
Otherwise, the original position and orientation are preserved.
An empty rotation leaves the represented state unchanged.

## Invariants

- The cube dimension belongs to `[2, 7]`.
- The position identifier belongs to `[0, N³ - 1]`.
- The associated orientation is a valid `Spin`.
- Every position belongs to exactly one layer along each coordinate axis.
- Layer membership is consistent with the position identifier.

## Preconditions and postconditions

### Preconditions

- A supplied position identifier must be smaller than `N³`.
- Orientation and rotation operands must satisfy their respective class contracts.

The position identifier is validated using an assertion.

### Postconditions

- Every valid construction produces a valid spatial position and orientation state.
- Unrestricted rotation transforms both components consistently.
- Conditional rotation transforms only affected positions.
- Rotation followed by its inverse restores both components.
- All public operations preserve the original object.

## Implementation support: CPositionLookUp

The `CPositionLookUp<N>` class provides precomputed spatial information for every position.

It contains two lookup tables:

```cpp
Layers<N> m_layers[N * N * N];
PosID m_rotation[24][N * N * N];
```

The first table associates each position with its three containing layers.
The second table associates every orientation and position with the resulting rotated position identifier.

The public interface consists of:

```cpp
constexpr CPositionLookUp();

constexpr Layers<N> layers(PosID id) const;

constexpr PosID rotate( Spin spin, PosID id ) const;
```

Both query functions require a valid position identifier, checked using assertions.

The rotation table is constructed by transforming the three layers containing each position and reconstructing the resulting position identifier.

`CPosition<N>` uses a shared `static constexpr` lookup object for each cube dimension.

## Design decisions

### Separation of position and orientation

Spatial location and orientation are represented independently. Neither component is derived from the other.

### Precomputed spatial transformations

Lookup tables avoid repeated coordinate calculations during position queries and rotations.

### Complete spatial coverage

Surface and interior positions use the same representation and transformation rules.

### Non-mutating transformations

Rotation operations return new values without modifying the original object.

## Verification

The implementation is verified by:

- `tests/spatial/test_cposition.cpp`
- `tests/spatial/test_cposition_lookup.cpp`

Verification covers all supported cube dimensions.

### CPosition

- Construction for every position and orientation state.
- Position identification and layer membership.
- Unrestricted rotation for every position, orientation state, and applied orientation.
- Conditional rotation for every position, orientation state, and elementary rotation, including the empty rotation.
- Agreement with independent coordinate and orientation transformations.
- Inverse transformations.
- Preservation of the original object.

### CPositionLookUp

- Layer membership for every position.
- Identity transformations.
- Agreement with independent coordinate-based transformations.
- Validity of resulting position identifiers.
- Inverse and composition properties.
- Consistency between position transformations and layer transformations.

Verification combines exhaustive compile-time and runtime checks.
