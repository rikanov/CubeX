#include <crotation.h>
#include "../reference_orientation.h"
#include <iostream>
#include <utility>

namespace
{
using CubeSizes = std::integer_sequence<size_t, 2, 3, 4, 5, 6, 7>;
constexpr int Twists[3][4] = { { 0, 3, 12, 15 }, { 0, 8, 6, 2 }, { 0, 13, 18, 7 } };

template <size_t N>
constexpr bool testComponents()
{
  const CRotation<N> empty;
  if ( empty.id() != 0 || !empty.isEmpty() || int( empty.axis() ) != 0 || empty.layerID() != 0 ||
       empty.turn().id() != 0 || empty.layers().mask() != 0 || empty.spin().id() != 0 ||
       !( empty == CRotation<N>( RotID( 0 ) ) ) || !( empty.inv() == empty ) )
    return false;

  for ( int a = 1; a <= 3; ++a )
    for ( size_t l = 0; l < N; ++l )
      for ( int t = 0; t < 4; ++t )
      {
        const RotID id = t == 0 ? 0 : 3 * N * ( a - 1 ) + 3 * l + t;
        const CRotation<N> r{ Axis( a ), LayerID( l ), Turn( t ) };
        if ( r.id() != id || !( r == CRotation<N>( id ) ) ||
             !( r == CRotation<N>( Axis( -a ), LayerID( N - 1 - l ), Turn( -t ) ) ) )
          return false;
        if ( t == 0 )
        {
          if ( !( r == empty ) )
            return false;
        }
        else if ( r.isEmpty() || int( r.axis() ) != a || r.layerID() != l || r.turn().id() != t ||
                  r.layers().mask() != ( 1u << ( ( a - 1 ) * N + l ) ) || r.spin().id() != Twists[a - 1][t] ||
                  r.inv().id() != 3 * N * ( a - 1 ) + 3 * l + 4 - t || !( r.inv().inv() == r ) )
          return false;
      }
  return true;
}

template <size_t N>
bool testTransformations()
{
  for ( int id = 0; id <= 9 * N; ++id )
    for ( int s = 0; s < 24; ++s )
    {
      const CRotation<N> r{ RotID( id ) };
      int expected = 0;
      if ( id != 0 )
      {
        const int a = ( id - 1 ) / ( 3 * N ) + 1;
        const int l = ( ( id - 1 ) / 3 ) % N;
        const int t = ( id - 1 ) % 3 + 1;
        const int image = reference::image( s, a );
        expected = image > 0 ? 3 * N * ( image - 1 ) + 3 * l + t : 3 * N * ( -image - 1 ) + 3 * ( N - 1 - l ) + 4 - t;
      }
      const auto rotated = r.rotate( Spin( s ) );
      if ( rotated.id() != expected || r.id() != id )
      {
        std::cerr << "CRotation<" << N << ">: transformation failed, rotation " << id << ", spin " << s << '\n';
        return false;
      }
      for ( int t = 0; t < 24; ++t )
        if ( !( rotated.rotate( Spin( t ) ) == r.rotate( Spin( reference::compose( t, s ) ) ) ) )
        {
          std::cerr << "CRotation<" << N << ">: composition failed, rotation " << id << ", spins " << s << ", " << t
                    << '\n';
          return false;
        }
    }
  return true;
}

template <typename Exception, typename F>
bool rejects( F operation )
{
  try
  {
    operation();
  }
  catch ( const Exception& )
  {
    return true;
  }
  catch ( ... )
  {
  }
  return false;
}

template <size_t N>
bool testInvalidArguments()
{
  for ( int id = 9 * N + 1; id <= 255; ++id )
    if ( !rejects<std::out_of_range>( [=] { CRotation<N>{ RotID( id ) }; } ) )
      return false;
  for ( int a : { -4, 0, 4 } )
    for ( int t = 0; t < 4; ++t )
      if ( !rejects<std::invalid_argument>( [=] { CRotation<N>{ Axis( a ), 0, Turn( t ) }; } ) )
        return false;
  for ( int l = N; l <= 255; ++l )
    for ( int a : { -3, -2, -1, 1, 2, 3 } )
      for ( int t = 0; t < 4; ++t )
        if ( !rejects<std::invalid_argument>( [=] { CRotation<N>{ Axis( a ), LayerID( l ), Turn( t ) }; } ) )
          return false;
  return true;
}

template <size_t... Ns>
constexpr bool testAllComponents( std::integer_sequence<size_t, Ns...> )
{
  return ( testComponents<Ns>() && ... );
}

template <size_t... Ns>
bool testAllRuntime( std::integer_sequence<size_t, Ns...> )
{
  return ( ( testTransformations<Ns>() && testInvalidArguments<Ns>() ) && ... );
}
} // namespace

static_assert( testAllComponents( CubeSizes{} ), "CRotation components failed." );
static_assert( CRotation<7>( _X, 0, Turn( 1 ) ).rotate( Spin() ).id() == 1 );

int main()
{
  if ( !testAllRuntime( CubeSizes{} ) )
  {
    std::cerr << "CRotation runtime verification failed.\n";
    return 1;
  }
  return 0;
}
