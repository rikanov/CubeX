# Axis

## Purpose

The `Axis` class represents directed coordinate axes and the zero axis.

It provides the elementary axis operations required by the algebraic and spatial models of CubeX.

## Mathematical foundations

The class represents the six signed coordinate unit vectors and the zero vector.

Multiplication represents the vector cross product restricted to this domain.

Axis inversion corresponds to vector negation.

## Representation

A single integer identifies the represented axis.

| Identifier | Constant | Facet |
|---:|---|---|
| -3 | `_Zi` | F |
| -2 | `_Yi` | U |
| -1 | `_Xi` | R |
| 0 | `_NA` | Space |
| 1 | `_X` | L |
| 2 | `_Y` | D |
| 3 | `_Z` | B |

## Public interface

### Construction and assignment

```cpp
constexpr Axis();
constexpr Axis( const int& id );
constexpr Axis( const Axis& axis );
constexpr void operator=( const Axis& axis );
```

The default constructor creates the zero axis.

Integer-based construction stores the supplied identifier without normalization or validation.

### Cross product

```cpp
constexpr Axis operator*( const Axis& axis ) const;
```

Returns the cross product of the two axes.

Parallel and antiparallel axes produce the zero axis.

A cross product involving the zero axis also produces the zero axis.

### Inversion

```cpp
constexpr Axis inv() const;
constexpr void invert();
```

The `inv()` function returns the opposite axis without modifying the original object.

The `invert()` function reverses the direction of the stored axis in place.

Inverting the zero axis leaves it unchanged.

### Representation queries

```cpp
constexpr operator int() const;
constexpr bool reverted() const;
constexpr char facet() const;
```

- The conversion operator returns the stored identifier.
- `reverted()` determines whether the identifier is negative.
- `facet()` returns the corresponding facet character.

### Stream output

```cpp
std::ostream& operator<<( std::ostream&, const Axis& );
```

Writes the corresponding facet character to the output stream.

## Invariants

- A valid axis identifier belongs to `[-3, 3]`.
- Opposite axes have opposite identifiers.
- The zero axis is represented by identifier zero.

## Preconditions and postconditions

### Preconditions

- An integer supplied to the constructor must belong to `[-3, 3]`.
- Axis operands must represent valid axes.

The integer constructor does not explicitly enforce its precondition.

### Postconditions

- Cross products of valid axes produce valid axes.
- The cross product is anticommutative.
- Double inversion restores the original axis.
- Non-mutating operations preserve their operands.

## Design decisions

The signed integer representation provides straightforward direction inversion and compact arithmetic operations.

The implicit integer conversion allows direct use of axis identifiers in comparisons and numerical expressions.

The class deliberately represents only coordinate unit vectors and the zero vector rather than arbitrary three-dimensional vectors.

## Verification

The implementation is verified by `tests/simplex/test_axis.cpp`.

Compile-time verification covers:

- Representation of all seven axis values.
- Default construction.
- Inversion and double inversion.
- Anticommutativity for all ordered axis pairs.
- Parallel, antiparallel, and zero products.
- Sign compatibility.
- Cyclic products of positive coordinate axes.
- Facet character representation.

Runtime verification covers stream output for all seven axis values.
