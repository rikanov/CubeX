# COrbit

## Purpose

The `COrbit<N>` class identifies a positional orbit within an `N × N × N` cube.

It provides a canonical identifier for the equivalence class of spatial positions reachable from one another through cube rotations.

## Responsibilities

- Determine the positional orbit of a supplied cube position.
- Provide a unique canonical identifier for each orbit within a fixed cube dimension.
- Determine whether two positional orbits are identical.

## Mathematical foundations

The rotational symmetry group of the cube partitions its spatial positions into disjoint orbits.

For a position `p`, its orbit consists of all positions obtainable by applying the 24 cube orientations to `p`.
Two positions belong to the same orbit if and only if one can be transformed into the other by a cube rotation.
The canonical representative of an orbit is the position with the smallest numerical position identifier among its members.
Only proper cube rotations are considered. Reflections are not included in the equivalence relation.
The orientation state associated with a `CPosition<N>` object does not affect its positional orbit.

## Representation

A `COrbit<N>` object stores a single `PosID` value identifying the canonical representative of the orbit.

The identifier belongs to the position identifier domain `[0, N³ - 1]`.

Orbit identifiers are unique within a fixed cube dimension but are not necessarily consecutive.

## Public interface

All public operations support constant evaluation through `constexpr`.

### Construction

```cpp
constexpr explicit COrbit( const CPosition<N>& pos );
```

Determines the canonical representative of the orbit containing the supplied position.

The constructor considers all 24 cube orientations and selects the smallest resulting position identifier.

The supplied position remains unchanged.

### Identification

```cpp
[[nodiscard]] constexpr PosID id() const;
```

Returns the position identifier of the canonical orbit representative.

### Equality

```cpp
[[nodiscard]] constexpr bool operator==( const COrbit& ) const;
```

Two orbits are equal if and only if their canonical identifiers are equal.

## Invariants

- The cube dimension belongs to `[2, 7]`, as established by the underlying spatial model.
- The stored identifier represents a valid spatial position.
- The stored identifier is the smallest position identifier within its orbit.
- All positions belonging to the same orbit produce the same identifier.
- Positions belonging to distinct orbits produce distinct identifiers.

## Preconditions and postconditions

### Preconditions

- The supplied position must satisfy the `CPosition<N>` contract.

### Postconditions

- Construction produces the canonical identifier of the supplied position's orbit.
- Construction from any other position within the same orbit produces an equal `COrbit` object.
- The result is independent of the orientation state of the supplied position.
- Constructing an orbit from its canonical representative preserves its identifier.
- Public operations do not modify existing orbit objects.

## Design decisions

### Canonical position identifier

Using the smallest position identifier provides a deterministic and unique orbit representation without requiring a separate orbit numbering scheme.

### Minimal representation

Only the canonical identifier is stored.

The class does not store or expose the complete set of orbit members.

### Orientation independence

Positional orbit identity depends exclusively on spatial position, not on the orientation state associated with that position.

### Complete spatial coverage

Both surface and interior positions participate in the same orbit classification.

## Verification

The implementation is verified by:

- `tests/spatial/test_corbit.cpp`

Verification exhaustively covers all spatial positions and all 24 orientations for every supported cube dimension.

The verification objectives include:

- Validity of canonical identifiers.
- Agreement with an independent coordinate-based reference transformation.
- Minimality of canonical representatives.
- Correct partitioning of the complete position domain.
- Independence from the supplied orientation state.
- Stability of canonical representatives.
- Chirality and distinction between rotational and reflectional equivalence.
- Expected orbit counts.

The expected orbit counts, including interior positions, are:

| Cube dimension | Orbit count |
|---:|---:|
| 2 | 1 |
| 3 | 4 |
| 4 | 4 |
| 5 | 10 |
| 6 | 11 |
| 7 | 21 |

Verification combines compile-time assertions with exhaustive runtime checks.
