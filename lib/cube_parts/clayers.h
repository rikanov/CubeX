#ifndef CUBEX_SPATIAL_LAYERS_H
#define CUBEX_SPATIAL_LAYERS_H

#include <base.h>
#include <spin.h>
#include <cassert>
#include <cstdint>

using Layer = uint8_t;

template <cube_size N>
class Layers
{
  static_assert( N >= 2 && N <= 7 );

  static constexpr uint32_t AxisMask = ( 1u << N ) - 1;
  static constexpr uint32_t FullMask = ( 1u << ( 3 * N ) ) - 1;

  uint32_t m_mask = 0;

  static constexpr uint8_t reverse( uint8_t mask )
  {
    uint8_t result = 0;

    for ( size_t i = 0; i < N; ++i )
    {
      result = ( result << 1 ) | ( mask & 1 );
      mask >>= 1;
    }

    return result;
  }

  static constexpr size_t offset( Axis axis )
  {
    return N * ( iabs( int( axis ) ) - 1 );
  }

  constexpr Layers axisSwap( Spin spin ) const
  {
    uint32_t result = 0;

    for ( int axis = 1; axis <= 3; ++axis )
    {
      const Axis target = spin.what( Axis( axis ) );
      const uint32_t block = ( m_mask >> offset( Axis( axis ) ) ) & AxisMask;

      result |= block << offset( target );
    }

    return Layers( result );
  }

  constexpr Layers axisReverse( Spin spin ) const
  {
    uint32_t result = m_mask;

    for ( int axis = 1; axis <= 3; ++axis )
    {
      const Axis target = spin.what( Axis( axis ) );

      if ( target.reverted() )
      {
        const size_t shift = offset( target );
        const uint8_t block = ( m_mask >> shift ) & AxisMask;

        result &= ~( AxisMask << shift );
        result |= uint32_t( reverse( block ) ) << shift;
      }
    }

    return Layers( result );
  }

public:
  constexpr Layers() = default;

  constexpr explicit Layers( uint32_t mask ) : m_mask( mask )
  {
    assert( ( mask & ~FullMask ) == 0 );
  }

  constexpr Layers( Axis axis, uint8_t mask )
  {
    assert( iabs( int( axis ) ) >= 1 );
    assert( iabs( int( axis ) ) <= 3 );
    assert( ( mask & ~AxisMask ) == 0 );

    if ( axis.reverted() )
      mask = reverse( mask );

    m_mask = uint32_t( mask ) << offset( axis );
  }

  constexpr uint32_t mask() const
  {
    return m_mask;
  }

  constexpr bool isEmpty() const
  {
    return m_mask == 0;
  }

  constexpr Layers operator|( Layers layers ) const
  {
    return Layers( m_mask | layers.m_mask );
  }

  constexpr Layers operator&( Layers layers ) const
  {
    return Layers( m_mask & layers.m_mask );
  }

  constexpr Layers rotate( Spin spin ) const
  {
    return axisSwap( spin ).axisReverse( spin );
  }
};

#endif
