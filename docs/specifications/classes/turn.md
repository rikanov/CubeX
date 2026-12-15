# Turn

## Purpose

The `Turn` class represents discrete rotation amounts expressed as multiples of a quarter-turn.
It provides the elementary turn arithmetic required by the cube rotation model.

## Mathematical foundations

The class represents the cyclic group of order four under addition modulo four.
The identity element is zero, and every element has a unique additive inverse.

## Representation

A single `uint8_t` data member stores the normalized turn identifier.

| Identifier | Rotation amount |
|---:|---|
| 0 | Identity |
| 1 | 90 degrees |
| 2 | 180 degrees |
| 3 | 270 degrees |

Rotation direction is interpreted relative to the associated directed axis.

## Public interface

### Construction

```cpp
constexpr Turn();
constexpr Turn( int id );
```

The default constructor creates the identity turn.
The integer-based constructor normalizes the supplied value modulo four into the range `[0, 3]`.

Both positive and negative integer arguments are supported.

### Addition

```cpp
constexpr Turn operator+( const Turn& turn ) const;
```

Returns the sum of the two turn identifiers modulo four.
Neither operand is modified.

### Identification

```cpp
constexpr uint8_t id() const;
```

Returns the normalized turn identifier.

### Stream output

```cpp
std::ostream& operator<<( std::ostream&, const Turn& );
```

Writes the numerical turn identifier to the output stream.

## Invariants

- The stored identifier belongs to `[0, 3]`.
- Identifier zero represents the identity turn.
- Every integer argument has a unique normalized representation.

## Preconditions and postconditions

The integer-based constructor accepts the entire value domain of `int`.

### Postconditions

- Construction produces a valid normalized turn.
- Addition produces a valid normalized turn.
- Addition is associative and commutative.
- Adding the identity preserves the original turn.
- Adding a turn and its additive inverse produces the identity.
- All non-mutating operations preserve their operands.

## Design decisions

Modulo normalization ensures that equivalent rotation amounts have identical representations.

The class represents rotation amounts independently of coordinate axes and spatial layer selections.

Its functionality is deliberately restricted to the elementary operations required by the cube rotation model.

## Verification

The implementation is verified by `tests/simplex/test_turn.cpp`.

Compile-time verification covers:

- Normalization of all integer arguments in `[-128, 127]`.
- Representation of all four turn values.
- Default construction.
- Addition for all 16 ordered pairs.
- Identity and inverse properties.
- Commutativity.
- Associativity for all 64 ordered triples.

Runtime verification covers stream output for all four turn values.
