#include <cposition.h>
#include "../reference_orientation.h"
#include <cstdint>
#include <iostream>
#include <type_traits>
#include <utility>

namespace
{
using CubeSizes = std::integer_sequence<size_t, 2, 3, 4, 5, 6, 7>;

template <size_t N>
constexpr uint32_t referenceMask( PosID id )
{
  return ( 1u << ( id % N ) ) | ( 1u << ( N + ( id / N ) % N ) ) | ( 1u << ( 2 * N + id / ( N * N ) ) );
}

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
constexpr bool matches( const CPosition<N>& position, PosID id, int state )
{
  return position.id() == id && position.state().id() == state && position.layers().mask() == referenceMask<N>( id );
}

template <size_t N>
constexpr bool testConstructors()
{
  bool result = matches( CPosition<N>(), 0, 0 );
  for ( PosID id = 0; id < N * N * N && result; ++id )
  {
    result = matches( CPosition<N>( id ), id, 0 );
    for ( int s = 0; s < 24 && result; ++s )
      result = matches( CPosition<N>( id, Spin( s ) ), id, s );
  }
  return result;
}

template <size_t... Ns>
constexpr bool testAllConstructors( std::integer_sequence<size_t, Ns...> )
{
  return ( std::bool_constant<testConstructors<Ns>()>::value && ... );
}

// Exhaustive position, orientation and spatial transformation combinations.
template <size_t N>
bool testRotations()
{
  bool result = true;
  for ( PosID id = 0; id < N * N * N && result; ++id )
    for ( int s = 0; s < 24 && result; ++s )
      for ( int t = 0; t < 24 && result; ++t )
      {
        const CPosition<N> position( id, Spin( s ) );
        const Spin spin( t );
        const PosID expected = referenceRotate<N>( t, id );
        const int state = reference::compose( t, s );
        const auto rotated = position.rotate( spin );
        result = matches( rotated, expected, state ) && matches( position, id, s ) &&
                 matches( rotated.rotate( spin.inv() ), id, s );
        if ( !result )
          std::cerr << "CPosition<" << N << ">: rotation failed, position " << id << ", state " << s << ", spin " << t
                    << '\n';
      }
  return result;
}

// Every single-axis layer subset, including empty, for every position,
// orientation and spin. The temporary interface also accepts arbitrary spins.
template <size_t N>
bool testConditionalRotations()
{
  bool result = true;
  constexpr uint32_t AxisMask = ( 1u << N ) - 1;
  constexpr uint32_t FullMask = ( 1u << ( 3 * N ) ) - 1;
  for ( PosID id = 0; id < N * N * N && result; ++id )
    for ( int s = 0; s < 24 && result; ++s )
      for ( int t = 0; t < 24 && result; ++t )
      {
        const CPosition<N> position( id, Spin( s ) );
        const Spin spin( t );
        const uint32_t occupied = referenceMask<N>( id );
        const PosID expected = referenceRotate<N>( t, id );
        const int state = reference::compose( t, s );
        const auto check = [&]( uint32_t mask )
        {
          const bool affected = ( occupied & mask ) != 0;
          const auto rotated = position.rotate( Layers<N>( mask ), spin );
          const bool ok =
              matches( rotated, affected ? expected : id, affected ? state : s ) && matches( position, id, s );
          if ( !ok )
            std::cerr << "CPosition<" << N << ">: conditional rotation failed, position " << id << ", state " << s
                      << ", spin " << t << ", mask " << mask << '\n';
          return ok;
        };
        for ( size_t axis = 0; axis < 3 && result; ++axis )
          for ( uint32_t mask = 0; mask <= AxisMask && result; ++mask )
            result = check( mask << ( axis * N ) );
        // Representative multi-axis masks, not exhaustive over all 2^(3*N) masks.
        if ( result )
          result = check( FullMask ) && check( FullMask ^ occupied ) && check( occupied ) &&
                   check( FullMask & 0x55555555u ) && check( FullMask & 0xAAAAAAAAu );
      }
  return result;
}

template <size_t... Ns>
bool testAllRuntime( std::integer_sequence<size_t, Ns...> )
{
  bool result = true;
  ( ( result = testRotations<Ns>() && result ), ... );
  ( ( result = testConditionalRotations<Ns>() && result ), ... );
  return result;
}
} // namespace

static_assert( testAllConstructors( CubeSizes{} ), "CPosition construction failed." );

int main()
{
  return testAllRuntime( CubeSizes{} ) ? 0 : 1;
}
