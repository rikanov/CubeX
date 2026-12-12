#include "factorial.h"

#include <algorithm>
#include <array>
#include <cstdlib>
#include <iostream>
#include <numeric>

namespace
{
constexpr bool testConstants()
{
  constexpr std::array<std::uint32_t, 13> expected{ 1,    1,     2,      6,       24,       120,      720,
                                                    5040, 40320, 362880, 3628800, 39916800, 479001600 };
  for ( int n = 0; n <= 12; ++n )
    if ( factorial( n ) != expected[n] )
      return false;
  std::array<int, 4> p{ 3, 0, 2, 1 };
  if ( encodePermutation( p ) != 19 )
    return false;
  std::array<int, 4> decoded{};
  decodePermutation( 19, decoded );
  return decoded == p && encodePermutation( {} ) == 0;
}
static_assert( testConstants() );

void check( bool condition, const char* message, int n, std::uint32_t code )
{
  if ( !condition )
  {
    std::cerr << message << ": n=" << n << ", code=" << code << '\n';
    std::exit( EXIT_FAILURE );
  }
}

// Independent reference: count inversions to the right of each element.
std::uint32_t referenceRank( std::span<const int> p )
{
  std::uint32_t code = 0;
  for ( std::size_t i = 0; i < p.size(); ++i )
  {
    std::uint32_t digit = 0;
    for ( std::size_t j = i + 1; j < p.size(); ++j )
      if ( p[j] < p[i] )
        ++digit;
    code = code * static_cast<std::uint32_t>( p.size() - i ) + digit;
  }
  return code;
}
} // namespace

int main()
{
  check( testConstants(), "Constants", 0, 0 );
  std::uint64_t exhaustiveCount = 0;
  std::uint64_t sampledCount = 0;
  std::array<int, 12> storage{}, output{};
  for ( int n = 0; n <= 12; ++n )
  {
    auto p = std::span<int>( storage ).first( n );
    auto decoded = std::span<int>( output ).first( n );
    std::iota( p.begin(), p.end(), 0 );
    if ( n <= 9 )
    {
      std::uint32_t code = 0;
      do
      {
        check( encodePermutation( p ) == code, "Encode", n, code );
        decodePermutation( code, decoded );
        check( std::equal( p.begin(), p.end(), decoded.begin() ), "Decode", n, code );
        ++code;
        ++exhaustiveCount;
      } while ( std::next_permutation( p.begin(), p.end() ) );
      check( code == factorial( n ), "Count", n, code );
    }
    else
    {
      std::uint32_t state = 0x12345678u;
      for ( int i = 0; i < 10002; ++i )
      {
        state = state * 1664525u + 1013904223u;
        const auto code = i == 0 ? 0u : i == 1 ? factorial( n ) - 1 : state % factorial( n );
        decodePermutation( code, decoded );
        check( std::is_permutation( p.begin(), p.end(), decoded.begin() ), "Validity", n, code );
        check( referenceRank( decoded ) == code, "Reference rank", n, code );
        check( encodePermutation( decoded ) == code, "Round trip", n, code );
        ++sampledCount;
      }
      std::reverse( p.begin(), p.end() );
      check( encodePermutation( p ) == factorial( n ) - 1, "Reverse", n, factorial( n ) - 1 );
    }
  }
  std::cout << "PASS: " << exhaustiveCount << " exhaustive permutations, " << sampledCount << " sampled codes\n";
}
