# Layers

## Purpose

The `Layers<N>` class represents a set of coordinate-aligned layers within an `N × N × N` cube.

It provides a compact representation of layer selections, set operations, and transformations under cube rotations.

## Responsibilities

- Represent layer selections along the three coordinate axes.
- Interpret layer indices relative to directed axes.
- Provide union and intersection operations.
- Transform layer sets under arbitrary cube orientations.

## Mathematical foundations

An `N × N × N` cube has `N` layers along each of its three coordinate axes, resulting in a domain of `3N` distinct layers.

A layer is identified by its coordinate axis and an index in the range `[0, N - 1]`.

Reversing the direction of an axis transforms the corresponding layer index according to:

```
i → N - 1 - i
```

Every cube orientation induces a permutation of the layer domain.

Consequently, rotation preserves layer-set cardinality, union, and intersection.

## Representation

A `Layers<N>` object stores its complete state in a single `uint32_t` data member.

The lowest `3N` bits are divided into three consecutive blocks:

| Bit range | Coordinate axis |
|---|---|
| `0` to `N - 1` | X |
| `N` to `2N - 1` | Y |
| `2N` to `3N - 1` | Z |

Each set bit represents a selected layer.
All remaining bits must be zero.

The supported cube dimensions range from 2 to 7, inclusive. Unsupported dimensions are rejected at compile time.

## Public interface

All public operations support constant evaluation through `constexpr`.

### Construction

```cpp
constexpr Layers();
constexpr explicit Layers(uint32_t mask);
constexpr Layers(Axis axis, uint8_t mask);
```

The default constructor creates an empty layer set.
The mask-based constructor creates a layer set from its complete packed representation.
The axis-based constructor creates a layer set along a single directed coordinate axis.
For a negative axis, the supplied layer mask is reversed within its `N`-bit domain before being stored.

### State queries

```cpp
constexpr uint32_t mask() const;
constexpr bool isEmpty() const;
```

The `mask()` function returns the complete packed representation.

The `isEmpty()` function determines whether the layer set contains no selected layers.

### Set operations

```cpp
constexpr Layers operator|(Layers layers) const;
constexpr Layers operator&(Layers layers) const;
```

The union operator returns the set of layers belonging to either operand.
The intersection operator returns the set of layers belonging to both operands.
Neither operation modifies its operands.

These operations concern layer identities rather than the spatial union or intersection of the cube positions covered by those layers.

### Rotation

```cpp
constexpr Layers rotate(Spin spin) const;
```

Returns the image of the layer set under the supplied cube orientation.

Each coordinate axis is transformed according to the orientation. Layer indices are reversed whenever the corresponding transformed axis is negative.

The original layer set remains unchanged.

For a layer set `L` and orientations `s` and `t`, the following composition property holds:

```cpp
L.rotate(s).rotate(t).mask() == L.rotate(t * s).mask()
```

## Invariants

- The cube dimension belongs to `[2, 7]`.
- Only the lowest `3N` bits of the packed representation may be set.
- Every selected layer has a valid coordinate axis and layer index.
- Each layer is represented by exactly one bit.
- The empty layer set has a zero-valued representation.

## Preconditions and postconditions

### Preconditions

- A complete layer mask must not contain bits outside the lowest `3N` bits.
- An axis supplied to the axis-based constructor must be one of the six nonzero directed coordinate axes.
- A single-axis mask must not contain bits outside the lowest `N` bits.
- A rotation operand must represent a valid cube orientation.

The constructors check their mask and axis preconditions using assertions.

Violating these preconditions is outside the class contract. Assertions do not constitute release-mode input validation.

### Postconditions

- Every valid construction produces a valid layer set.
- Union and intersection preserve representation validity.
- Rotation preserves the number of selected layers.
- Rotation preserves union and intersection.
- Identity rotation preserves the original representation.
- Rotation followed by its inverse restores the original representation.
- All non-mutating operations preserve their operands.

## Design decisions

### Compact representation

A single 32-bit integer represents arbitrary layer selections across all three coordinate axes without dynamic memory allocation.

### Canonical axis representation

Layer selections are stored relative to positive coordinate axes.

Negative-axis inputs are normalized by reversing their layer indices, avoiding redundant representations of the same layer set.

### Separation of geometry and orientation

The class represents dimension-dependent layer selections while relying on `Spin` for dimension-independent orientation transformations.
It does not represent individual cube positions or orientation sets.

### Non-mutating operations

Set operations and rotations return new values, following the mathematical value semantics established in the development guidelines.

## Verification

The implementation is verified by:

- `tests/spatial/test_layers.cpp`

Verification covers all supported cube dimensions from 2 to 7.

The verification objectives include:

- Construction and packed representation.
- Positive and negative axis conventions.
- Empty and full layer sets.
- Union and intersection and their algebraic properties.
- Rotation against an independent reference transformation.
- Preservation of layer-set cardinality.
- Preservation of union and intersection under rotation.
- Identity, inverse, and composition properties.
- Preservation of the original layer set.

All singleton layer sets and all possible single-axis layer masks are verified against all 24 orientations.
Representative multi-axis layer sets are used to verify more general transformations and algebraic properties.

Verification combines compile-time assertions with runtime tests.
