#include <layermap.h>
#include "../reference_orientation.h"
#include <array>
#include <iostream>
#include <utility>

namespace
{
using CubeSizes = std::integer_sequence<size_t, 2, 3, 4, 5, 6, 7>;
constexpr SpinSet FullSpinSet = 0x00FFFFFFu;

template <size_t N>
constexpr uint32_t referenceLayers( PosID id, int spin )
{
  const size_t source[3] = { id % N, ( id / N ) % N, id / ( N * N ) };
  uint32_t result = 0;
  for ( int axis = 1; axis <= 3; ++axis )
  {
    const int image = reference::image( spin, axis );
    const size_t target = ( image < 0 ? -image : image ) - 1;
    const size_t layer = image < 0 ? N - 1 - source[axis - 1] : source[axis - 1];
    result |= 1u << ( target * N + layer );
  }
  return result;
}

template <size_t N>
bool testLayerMap()
{
  // Runtime construction avoids imposing an additional constexpr step limit.
  const LayerMap<N> map{};
  constexpr uint32_t FullMask = ( 1u << ( 3 * N ) ) - 1;
  constexpr uint32_t AxisMask = ( 1u << N ) - 1;

  for ( PosID id = 0; id < N * N * N; ++id )
  {
    const COrbit<N> orbit{ CPosition<N>( id ) };
    if ( orbit.id() != id )
      continue;

    std::array<uint32_t, 24> positions{};
    for ( int s = 0; s < 24; ++s )
      positions[s] = referenceLayers<N>( id, s );

    const auto check = [&]( uint32_t mask )
    {
      SpinSet expected = 0;
      for ( int s = 0; s < 24; ++s )
        if ( positions[s] & mask )
          expected |= 1u << s;
      const SpinSet actual = map.spinSet( orbit, Layers<N>( mask ) );
      if ( actual != expected )
      {
        std::cerr << "LayerMap<" << N << ">: orbit " << id << ", layers " << mask << ", expected " << expected
                  << ", got " << actual << '\n';
        return false;
      }
      return true;
    };

    if ( !check( 0 ) || !check( FullMask ) )
      return false;

    for ( int axis = 1; axis <= 3; ++axis )
    {
      SpinSet covered = 0;
      for ( LayerID layer = 0; layer < N; ++layer )
      {
        const uint32_t mask = 1u << ( ( axis - 1 ) * N + layer );
        if ( !check( mask ) )
          return false;
        const SpinSet spins = map.spinSet( orbit, Axis( axis ), layer );
        if ( spins != map.spinSet( orbit, Layers<N>( mask ) ) ||
             spins != map.spinSet( orbit, Axis( -axis ), LayerID( N - 1 - layer ) ) || ( covered & spins ) != 0 )
        {
          std::cerr << "LayerMap<" << N << ">: axis partition/overload failed for orbit " << id << '\n';
          return false;
        }
        covered |= spins;
        // A turn around this axis must preserve membership in this layer.
        for ( int turn = 1; turn <= 3; ++turn )
        {
          const int rotation = Spin( Axis( axis ), Turn( turn ) ).id();
          for ( int s = 0; s < 24; ++s )
          {
            const int target = reference::compose( rotation, s );
            if ( target < 0 || bool( spins & ( 1u << s ) ) != bool( spins & ( 1u << target ) ) )
            {
              std::cerr << "LayerMap<" << N << ">: layer invariance failed for orbit " << id << '\n';
              return false;
            }
          }
        }
      }
      if ( covered != FullSpinSet )
        return false;
      // Exhaust all subsets of layers on one axis.
      for ( uint32_t mask = 0; mask <= AxisMask; ++mask )
        if ( !check( mask << ( ( axis - 1 ) * N ) ) )
          return false;
    }

    // Exercise unions across axes, including overlapping Spin sets.
    for ( size_t a = 0; a < 3 * N; ++a )
      for ( size_t b = a + 1; b < 3 * N; ++b )
      {
        if ( !check( ( 1u << a ) | ( 1u << b ) ) )
          return false;
        for ( size_t c = b + 1; c < 3 * N; ++c )
          if ( !check( ( 1u << a ) | ( 1u << b ) | ( 1u << c ) ) )
            return false;
      }
  }
  return true;
}

template <size_t... Ns>
bool testAll( std::integer_sequence<size_t, Ns...> )
{
  bool result = true;
  ( ( result = testLayerMap<Ns>() && result ), ... );
  return result;
}
} // namespace

constexpr LayerMap<2> SmallMap{};
static_assert( SmallMap.spinSet( COrbit<2>( CPosition<2>( 0 ) ), Layers<2>() ) == 0 );
static_assert( SmallMap.spinSet( COrbit<2>( CPosition<2>( 0 ) ), Layers<2>( 63u ) ) == FullSpinSet );

int main()
{
  return testAll( CubeSizes{} ) ? 0 : 1;
}
