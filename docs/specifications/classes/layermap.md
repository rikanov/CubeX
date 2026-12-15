# LayerMap

## Purpose

The `LayerMap<N>` class establishes a mapping between spatial layer selections and orientation sets for a given positional orbit of an `N × N × N` cube.

It provides the orientation masks required for spatially selective Patch rotations.

## Responsibilities

- Associate individual layers with orientation sets for each positional orbit.
- Construct orientation sets corresponding to arbitrary layer selections.
- Interpret layer indices relative to directed coordinate axes.
- Provide reusable spatial lookup data independent of individual Patch states.

## Mathematical foundations

For each positional orbit, its canonical representative establishes a reference position.
Every cube orientation maps this reference position to a position within the same orbit.
The orientation set associated with a layer selection contains exactly those orientations whose corresponding positions belong to at least one selected layer.
Different orientations may correspond to the same spatial position. Consequently, the cardinality of an orientation set does not necessarily equal the number of distinct spatial positions.
Rotations about a coordinate axis preserve membership in layers perpendicular to that axis.
The mathematical foundations of orientation sets and partial rotations are established in [Mathematical Foundations of CubeX](../../mathematics/mathematics.pdf).

## Representation

The class stores a precomputed lookup table:

```cpp
SpinSet m_map[N * N * N][3 * N];
```

The first index is the canonical orbit identifier.
The second index identifies an individual layer according to the packed representation of `Layers<N>`.
Only rows corresponding to canonical orbit representatives are populated. All other rows remain zero-initialized.
Each populated entry contains the orientation set associated with the corresponding orbit and layer.

## Public interface

All public operations support constant evaluation through `constexpr`.

### Construction

```cpp
constexpr LayerMap();
```

Constructs the complete lookup table for the specified cube dimension, including all positional orbits.
Both surface and interior positions are considered.

### Orientation set queries

```cpp
[[nodiscard]] constexpr SpinSet spinSet( COrbit<N> orbit, Layers<N> layers ) const;
```

Returns the union of the orientation sets associated with the selected layers of the specified orbit.
An orientation is included if its corresponding position belongs to at least one selected layer.
An empty layer selection produces an empty orientation set.
A complete layer selection produces the full 24-element orientation set.

```cpp
[[nodiscard]] constexpr SpinSet spinSet( COrbit<N> orbit, Axis axis, LayerID layer ) const;
```

Returns the orientation set associated with an individual layer.
This overload is equivalent to:

```cpp
spinSet(orbit, Layers<N>(axis, 1u << layer))
```

Negative-axis conventions are handled by `Layers<N>`.

## Invariants

- The cube dimension belongs to `[2, 7]`.
- Every stored orientation set contains only valid orientation bits.
- Every populated row corresponds to a canonical orbit representative.
- The orientation sets of all individual layers along a fixed positive axis form a partition of the 24 orientations.
- Each individual layer's orientation set is invariant under rotations about its corresponding coordinate axis.
- The lookup table remains unchanged after construction through the public interface.

## Preconditions and postconditions

### Preconditions

- The supplied orbit must be valid.
- The supplied layer selection must satisfy the `Layers<N>` contract.
- An individual layer index must belong to `[0, N - 1]`.
- An individual layer axis must be a valid nonzero directed coordinate axis.

The individual layer index is checked using an assertion. Axis validation is delegated to `Layers<N>`.

### Postconditions

- Every query returns a valid orientation set.
- The returned set contains exactly the orientations associated with the requested layer selection.
- Combining layer selections corresponds to taking the union of their orientation sets.
- Queries do not modify the lookup table.

## Design decisions

### Separation of spatial geometry and algebra

The class translates spatial layer selections into orientation masks without depending on individual Patch states.
This allows spatially selective transformations to be performed using the dimension-independent algebraic interface of `Patch`.

### Precomputed lookup

Orientation sets are computed during construction and reused by subsequent queries.

### Direct orbit indexing

Canonical position identifiers are used directly as lookup-table indices.
This deliberately accepts unused rows in exchange for straightforward indexing without an additional orbit-index translation mechanism.

### Complete spatial coverage

Interior positions are treated in the same manner as surface positions. No special-case representation is required.

## Verification

The implementation is verified by:

- `tests/spatial/test_layermap.cpp`

Verification covers all supported cube dimensions and all positional orbits.

The verification objectives include:

- Agreement with an independent coordinate-based reference transformation.
- Empty and complete layer selections.
- All individual layers.
- Equivalence of the two query overloads.
- Positive and negative axis conventions.
- Partitioning of orientations along each coordinate axis.
- Layer invariance under all non-identity rotations about the corresponding axis.
- All possible single-axis layer selections.
- All two-layer and three-layer combinations, including selections across different axes.

Compile-time checks additionally verify empty and complete layer selections for `LayerMap<2>`.

Arbitrary multi-axis layer selections are not exhaustively enumerated.
