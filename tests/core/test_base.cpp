#include <base.h>

// Compile time integer absolute value
static_assert( iabs( -3 ) == 3, "Compile time integer absolute value of -3 failed." );
static_assert( iabs( -2 ) == 2, "Compile time integer absolute value of -2 failed." );
static_assert( iabs( -1 ) == 1, "Compile time integer absolute value of -1 failed." );
static_assert( iabs( 0 ) == 0, "Compile time integer absolute value of 0 failed." );
static_assert( iabs( 1 ) == 1, "Compile time integer absolute value of 1 failed." );
static_assert( iabs( 2 ) == 2, "Compile time integer absolute value of 2 failed." );
static_assert( iabs( 3 ) == 3, "Compile time integer absolute value of 3 failed." );

// Compile time integer signum
static_assert( isgn( -3 ) == -1, "Compile time integer signum value of -3 failed." );
static_assert( isgn( 0 ) == 0, "Compile time integer signum value of 0 failed." );
static_assert( isgn( 3 ) == 1, "Compile time integer signum value of 3 failed." );

static_assert( isgn( -3LL ) == -1, "Compile time integer signum value of -3LL failed." );
static_assert( isgn( 0LL ) == 0, "Compile time integer signum value of 0LL failed." );
static_assert( isgn( 3LL ) == 1, "Compile time integer signum value of 3LL failed." );

static_assert( isgn( 0U ) == 0, "Compile time integer signum value of 0U failed." );
static_assert( isgn( 3U ) == 1, "Compile time integer signum value of 3U failed." );

static_assert( isgn( 0ULL ) == 0, "Compile time integer signum value of 0ULL failed." );
static_assert( isgn( 3ULL ) == 1, "Compile time integer signum value of 3ULL failed." );

namespace
{
//pow24
constexpr bool testPow24()
{
  bool result = true;
  for ( std::size_t n = 0, expected = 1; n < 7; ++n )
  {
    if ( pow24( n ) != expected )
    {
      result = false;
      break;
    }
    expected *= 24;
  }
  return result;
}
} // namespace

static_assert( testPow24(), "Power of 24 test failed." );

int main()
{
  return 0;
}
