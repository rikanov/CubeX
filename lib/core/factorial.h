#ifndef CUBEX_CORE_FACTORIAL_H
#define CUBEX_CORE_FACTORIAL_H

#include "bit64set.h"

#include <array>
#include <cassert>
#include <cstdint>
#include <span>

inline constexpr auto FactorialLookUp = []
{
  std::array<std::uint32_t, 13> values{};
  values[0] = 1;
  for ( std::uint32_t i = 1; i < values.size(); ++i )
    values[i] = i * values[i - 1];
  return values;
}();

// Precondition: 0 <= n <= 12.
[[nodiscard]] constexpr std::uint32_t factorial( int n ) noexcept
{
  assert( n >= 0 && n <= 12 );
  return FactorialLookUp[n];
}

// Returns the lexicographic rank of a permutation of [0, n).
// Precondition: n <= 12 and every index occurs exactly once.
[[nodiscard]] constexpr std::uint32_t encodePermutation( std::span<const int> permutation ) noexcept
{
  assert( permutation.size() <= 12 );
  int remaining = static_cast<int>( permutation.size() );
  BitSet<std::uint16_t> available( static_cast<std::uint16_t>( ( 1u << remaining ) - 1u ) );
  std::uint32_t code = 0;
  for ( const int value : permutation )
  {
    assert( value >= 0 && static_cast<std::size_t>( value ) < permutation.size() );
    assert( available.contains( value ) );
    code = code * remaining + available.rank( value );
    available.remove( value );
    --remaining;
  }
  return code;
}

// Reconstructs a permutation of [0, n) from its lexicographic rank.
// Precondition: n <= 12 and code < n!.
constexpr void decodePermutation( std::uint32_t code, std::span<int> permutation ) noexcept
{
  assert( permutation.size() <= 12 );
  int remaining = static_cast<int>( permutation.size() );
  assert( code < factorial( remaining ) );
  BitSet<std::uint16_t> available( static_cast<std::uint16_t>( ( 1u << remaining ) - 1u ) );
  for ( int& value : permutation )
  {
    const auto weight = factorial( --remaining );
    auto rank = code / weight;
    code %= weight;
    auto candidates = available;
    while ( rank != 0 )
    {
      candidates.pop();
      --rank;
    }
    value = candidates.pop();
    available.remove( value );
  }
}

#endif // CUBEX_CORE_FACTORIAL_H
