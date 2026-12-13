#include <binom.h>
#include <iostream>

namespace
{

constexpr uint32_t referenceBinom( int n, int k ) noexcept
{
  uint32_t result = 1;

  if ( k > n )
    result = 0;
  else
  {
    for ( int i = 1; i <= k; ++i )
      result = result * ( n - i + 1 ) / i;
  }

  return result;
}

constexpr bool testBinom() noexcept
{
  bool passed = true;

  for ( int n = 0; n <= 24; ++n )
  {
    for ( int k = 0; k <= 5; ++k )
    {
      if ( binom( n, k ) != referenceBinom( n, k ) )
        passed = false;
    }
  }

  return passed;
}

static_assert( testBinom() );

} // namespace

int main()
{
  bool passed = true;

  for ( int n = 0; n <= 24; ++n )
  {
    for ( int k = 0; k <= 5; ++k )
    {
      const auto expected = referenceBinom( n, k );
      const auto actual = binom( n, k );

      if ( actual != expected )
      {
        std::cerr << "binom(" << n << ", " << k << "): ";
        std::cerr << "expected " << expected << ", got " << actual << '\n';

        passed = false;
      }
    }
  }

  return passed ? 0 : 1;
}
