#include <corbit.h>
#include "../reference_orientation.h"
#include <array>
#include <iostream>
#include <utility>

namespace
{
using CubeSizes = std::integer_sequence<size_t, 2, 3, 4, 5, 6, 7>;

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
constexpr int chirality( PosID id )
{
  const int x = 2 * int( id % N ) - int( N - 1 );
  const int y = 2 * int( ( id / N ) % N ) - int( N - 1 );
  const int z = 2 * int( id / ( N * N ) ) - int( N - 1 );
  const int value = x * y * z * ( x * x - y * y ) * ( y * y - z * z ) * ( z * z - x * x );
  return ( value > 0 ) - ( value < 0 );
}

template <size_t N>
bool testOrbits()
{
  constexpr size_t Count = N * N * N;
  constexpr size_t Expected[] = { 1, 4, 4, 10, 11, 21 };
  std::array<PosID, Count> ids{};
  size_t count = 0;
  for ( PosID id = 0; id < Count; ++id )
  {
    const COrbit<N> orbit{ CPosition<N>( id ) };
    ids[id] = orbit.id();
    if ( orbit.id() >= Count )
      return false;
    if ( orbit.id() == id )
      ++count;
  }
  for ( PosID id = 0; id < Count; ++id )
  {
    std::array<bool, Count> reachable{};
    PosID minimum = id;
    for ( int s = 0; s < 24; ++s )
    {
      const PosID target = referenceRotate<N>( s, id );
      reachable[target] = true;
      if ( target < minimum )
        minimum = target;
      if ( COrbit<N>( CPosition<N>( id, Spin( s ) ) ).id() != ids[id] )
        return false;
    }
    if ( ids[id] != minimum || ids[ids[id]] != ids[id] )
    {
      std::cerr << "COrbit<" << N << ">: wrong representative for " << id << '\n';
      return false;
    }
    for ( PosID other = 0; other < Count; ++other )
      if ( ( ids[id] == ids[other] ) != reachable[other] )
      {
        std::cerr << "COrbit<" << N << ">: wrong partition for " << id << ", " << other << '\n';
        return false;
      }
    const PosID mirror = PosID( id - id % N + N - 1 - id % N );
    if ( ( ids[id] != ids[mirror] ) != ( chirality<N>( id ) != 0 ) )
    {
      std::cerr << "COrbit<" << N << ">: chirality failed for " << id << '\n';
      return false;
    }
  }
  if ( count != Expected[N - 2] )
  {
    std::cerr << "COrbit<" << N << ">: expected " << Expected[N - 2] << " orbits, got " << count << '\n';
    return false;
  }
  return true;
}

template <size_t... Ns>
bool testAll( std::integer_sequence<size_t, Ns...> )
{
  bool result = true;
  ( ( result = testOrbits<Ns>() && result ), ... );
  return result;
}
} // namespace

static_assert( COrbit<7>( CPosition<7>( 342 ) ).id() == 0 );
static_assert( COrbit<6>( CPosition<6>( 8 ) ) != COrbit<6>( CPosition<6>( 9 ) ) );

int main()
{
  return testAll( CubeSizes{} ) ? 0 : 1;
}
