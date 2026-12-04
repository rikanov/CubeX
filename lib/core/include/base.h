#ifndef CUBEX_CORE_BASE_H
#define CUBEX_CORE_BASE_H

#include <text_output.h> // Transitional dependency until Axis and CLI are revised.
#include <algorithm>
#include <cassert>
#include <concepts>
#include <cstddef>
#include <initializer_list>
#include <iterator>
#include <type_traits>

// Immutable cube dimension, determined at compile time or construction.
using cube_size = const std::size_t;

// Precondition: the absolute value of x is representable as int.
[[nodiscard]] constexpr int iabs( int x ) noexcept
{
  return x < 0 ? -x : x;
}

static_assert( iabs( -3 ) == 3 );
static_assert( iabs( -2 ) == 2 );
static_assert( iabs( -1 ) == 1 );
static_assert( iabs( 0 ) == 0 );
static_assert( iabs( 1 ) == 1 );
static_assert( iabs( 2 ) == 2 );
static_assert( iabs( 3 ) == 3 );

template <std::integral Type>
[[nodiscard]] constexpr int sgn( Type x ) noexcept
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
