#include <cposition_lookup.h>
#include "../reference_orientation.h"
#include <cstdint>
#include <iostream>
#include <type_traits>
#include <utility>

namespace
{

using CubeSizes = std::integer_sequence<size_t, 2, 3, 4, 5, 6, 7>;

template <size_t N>
constexpr CPositionLookUp<N> LookUp{};

// Independent reference: transform coordinates, not layer masks.
template <size_t N>
constexpr PosID referenceRotate( int spin, PosID id )
{
  const size_t source[3] = { id % N, ( id / N ) % N, id / ( N * N ) };
  size_t target[3]{};

  for ( int axis = 1; axis <= 3; ++axis )
  {
    const int image = reference::image( spin, axis );
    const int index = ( image < 0 ? -image : image ) - 1;
    target[index] = image < 0 ? N - 1 - source[axis - 1] : source[axis - 1];
  }

  return PosID( target[0] + N * target[1] + N * N * target[2] );
}

template <size_t N>
constexpr bool testLayers()
{
  bool result = true;

  for ( size_t z = 0; z < N && result; ++z )
    for ( size_t y = 0; y < N && result; ++y )
      for ( size_t x = 0; x < N && result; ++x )
      {
        const PosID id = PosID( x + N * y + N * N * z );
        const uint32_t expected = ( 1u << x ) | ( 1u << ( N + y ) ) | ( 1u << ( 2 * N + z ) );
        result = LookUp<N>.layers( id ).mask() == expected;
      }

  return result;
}

template <size_t N>
constexpr bool testIdentity()
{
  bool result = true;

  for ( PosID id = 0; id < N * N * N && result; ++id )
    result = LookUp<N>.rotate( Spin(), id ) == id;

  return result;
}

template <size_t... Ns>
constexpr bool testAllLayers( std::integer_sequence<size_t, Ns...> )
{
  return ( std::bool_constant<testLayers<Ns>()>::value && ... );
}

template <size_t... Ns>
constexpr bool testAllIdentities( std::integer_sequence<size_t, Ns...> )
{
  return ( std::bool_constant<testIdentity<Ns>()>::value && ... );
}

// Runtime verification. Check bounds before using returned identifiers.
template <size_t N>
bool testRuntime()
{
  const auto& lookup = LookUp<N>;
  bool result = true;

  for ( PosID id = 0; id < N * N * N && result; ++id )
    for ( int s = 0; s < 24 && result; ++s )
    {
      const Spin spin( s );
      const PosID rotated = lookup.rotate( spin, id );
      const PosID expected = referenceRotate<N>( s, id );

      if ( rotated >= N * N * N || rotated != expected )
      {
        std::cerr << "CPositionLookUp<" << N << ">: reference mismatch, position " << id << ", spin " << s
                  << ", expected " << expected << ", actual " << rotated << '\n';
        result = false;
      }
      else if ( lookup.rotate( spin.inv(), rotated ) != id )
      {
        std::cerr << "CPositionLookUp<" << N << ">: inverse failed, position " << id << ", spin " << s << '\n';
        result = false;
      }
      else if ( lookup.layers( rotated ).mask() != lookup.layers( id ).rotate( spin ).mask() )
      {
        std::cerr << "CPositionLookUp<" << N << ">: layer consistency failed, position " << id << ", spin " << s
                  << '\n';
        result = false;
      }
      else
      {
        for ( int t = 0; t < 24 && result; ++t )
        {
          const Spin next( t );
          result = lookup.rotate( next, rotated ) == lookup.rotate( next * spin, id );

          if ( !result )
            std::cerr << "CPositionLookUp<" << N << ">: composition failed, position " << id << ", spins " << s << ", "
                      << t << '\n';
        }
      }
    }

  return result;
}

template <size_t... Ns>
bool testAllRuntime( std::integer_sequence<size_t, Ns...> )
{
  bool result = true;

  ( ( result = testRuntime<Ns>() && result ), ... );

  return result;
}

} // namespace

static_assert( testAllLayers( CubeSizes{} ), "CPositionLookUp layer representation failed." );
static_assert( testAllIdentities( CubeSizes{} ), "CPositionLookUp identity failed." );

int main()
{
  return testAllRuntime( CubeSizes{} ) ? 0 : 1;
}
