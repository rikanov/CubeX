#ifndef CUBEX_CORE_BASE_H
#define CUBEX_CORE_BASE_H

#include <cstdint>
#include <ostream>
#include <string>
#include <algorithm>
#include <cassert>
#include <concepts>
#include <cstddef>
#include <initializer_list>
#include <iterator>
#include <type_traits>

// Immutable cube dimension, determined at compile time or construction.
using cube_size = const std::size_t;

// Identifiers for cube positions and elementary rotations.
using PosID = uint16_t;   // Position index in [0, N^3 - 1].
using RotID = uint8_t;    // Rotation index in [0, 9*N]; 0 denotes the empty rotation.
using LayerID = uint8_t;  // Layer index in [0, N - 1].
using SpinSet = uint32_t; // Set of Spin IDs encoded as a 24-bit mask.
using PermID = uint8_t;   // Permutation index for up to 5 elements, in [0, 119].
using PatchID = uint32_t; // Dense, zero-based Patch index for a fixed element count.

// Precondition: the absolute value of x is representable as int.
[[nodiscard]] constexpr int iabs( int x ) noexcept
{
  return x < 0 ? -x : x;
}

template <std::integral Type>
[[nodiscard]] constexpr int isgn( Type x ) noexcept
{
  if constexpr ( std::is_signed_v<Type> )
  {
    return ( Type( 0 ) < x ) - ( x < Type( 0 ) );
  }
  else
  {
    return Type( 0 ) < x;
  }
}

// Precondition: 0 <= pow <= 6.
[[nodiscard]] constexpr std::size_t pow24( int pow ) noexcept
{
  assert( pow >= 0 && pow <= 6 );
  constexpr std::size_t powers[] = { 1, 24, 576, 13824, 331776, 7962624, 191102976 };
  return powers[pow];
}

#endif // CUBEX_CORE_BASE_H
