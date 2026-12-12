#ifndef CUBEX_SPATIAL_LAYERMAP_H
#define CUBEX_SPATIAL_LAYERMAP_H

#include <corbit.h>
#include <bit>

template <cube_size N>
class LayerMap
{
  static_assert( N >= 2 && N <= 7 );

  SpinSet m_map[N * N * N][3 * N]{};

public:
  constexpr LayerMap()
  {
    for ( PosID id = 0; id < N * N * N; ++id )
    {
      const CPosition<N> pos( id );
      const COrbit<N> orbit( pos );

      if ( orbit.id() != id )
        continue;

      for ( int s = 0; s < 24; ++s )
      {
        const auto rotated = pos.rotate( Spin( s ) );
        uint32_t mask = rotated.layers().mask();

        while ( mask )
        {
          const auto index = std::countr_zero( mask );

          m_map[id][index] |= 1u << s;
          mask &= mask - 1;
        }
      }
    }
  }

  [[nodiscard]] constexpr SpinSet spinSet( COrbit<N> orbit, Layers<N> layers ) const
  {
    SpinSet result = 0;
    uint32_t mask = layers.mask();

    while ( mask )
    {
      const auto index = std::countr_zero( mask );

      result |= m_map[orbit.id()][index];
      mask &= mask - 1;
    }

    return result;
  }

  [[nodiscard]] constexpr SpinSet spinSet( COrbit<N> orbit, Axis axis, LayerID layer ) const
  {
    assert( layer < N );

    return spinSet( orbit, Layers<N>( axis, 1u << layer ) );
  }
};

#endif
