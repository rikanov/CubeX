#ifndef CUBEX_CORE_BINOM_H
#define CUBEX_CORE_BINOM_H

#include <array>
#include <cassert>
#include <cstdint>

inline constexpr auto BinomLookUp = []
{
  std::array<std::array<std::uint32_t, 6>, 25> values{};

  values[0][0] = 1;

  for ( int n = 1; n <= 24; ++n )
  {
    values[n][0] = 1;

    for ( int k = 1; k <= 5; ++k )
    {
      values[n][k] = values[n - 1][k - 1] + values[n - 1][k];
    }
  }

  return values;
}();

// Preconditions: 0 <= n <= 24 and 0 <= k <= 5.
// Returns zero if k > n.
[[nodiscard]] constexpr std::uint32_t binom( int n, int k ) noexcept
{
  assert( n >= 0 && n <= 24 );
  assert( k >= 0 && k <= 5 );

  return BinomLookUp[n][k];
}

#endif // CUBEX_CORE_BINOM_H
