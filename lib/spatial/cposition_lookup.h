#ifndef CUBEX_SPATIAL_CPOSITION_LOOKUP_H
#define CUBEX_SPATIAL_CPOSITION_LOOKUP_H

#include <base.h>
#include <clayers.h>
#include <bit>
#include <cassert>

template <cube_size N>
class CPositionLookUp
{
  static_assert( N >= 2 && N <= 7 );

  static constexpr size_t Count = N * N * N;
  static constexpr uint32_t AxisMask = ( 1u << N ) - 1;

  Layers<N> m_layers[Count]{};
  PosID m_rotation[24][Count]{};

  static constexpr Layers<N> toLayers( PosID id )
  {
    const size_t x = id % N;
    const size_t y = ( id / N ) % N;
    const size_t z = id / ( N * N );

    return Layers<N>( _X, 1u << x ) | Layers<N>( _Y, 1u << y ) | Layers<N>( _Z, 1u << z );
  }

  static constexpr PosID toPosID( Layers<N> layers )
  {
    const uint32_t mask = layers.mask();

    const uint32_t mx = mask & AxisMask;
    const uint32_t my = ( mask >> N ) & AxisMask;
    const uint32_t mz = ( mask >> ( 2 * N ) ) & AxisMask;

    assert( std::has_single_bit( mx ) );
    assert( std::has_single_bit( my ) );
    assert( std::has_single_bit( mz ) );

    const size_t x = std::countr_zero( mx );
    const size_t y = std::countr_zero( my );
    const size_t z = std::countr_zero( mz );

    return PosID( x + N * y + N * N * z );
  }

public:
  constexpr CPositionLookUp()
  {
    for ( PosID id = 0; id < Count; ++id )
      m_layers[id] = toLayers( id );

    for ( int s = 0; s < 24; ++s )
    {
      const Spin spin( s );

      Layers<N> xLayers[N]{};
      Layers<N> yLayers[N]{};
      Layers<N> zLayers[N]{};

      for ( size_t i = 0; i < N; ++i )
      {
        xLayers[i] = Layers<N>( _X, 1u << i ).rotate( spin );
        yLayers[i] = Layers<N>( _Y, 1u << i ).rotate( spin );
        zLayers[i] = Layers<N>( _Z, 1u << i ).rotate( spin );
      }

      for ( PosID id = 0; id < Count; ++id )
      {
        const size_t x = id % N;
        const size_t y = ( id / N ) % N;
        const size_t z = id / ( N * N );

        m_rotation[s][id] = toPosID( xLayers[x] | yLayers[y] | zLayers[z] );
      }
    }
  }

  [[nodiscard]] constexpr Layers<N> layers( PosID id ) const
  {
    assert( id < Count );

    return m_layers[id];
  }

  [[nodiscard]] constexpr PosID rotate( Spin spin, PosID id ) const
  {
    assert( id < Count );

    return m_rotation[spin.id()][id];
  }
};

#endif // CUBEX_SPATIAL_CPOSITION_LOOKUP_H
