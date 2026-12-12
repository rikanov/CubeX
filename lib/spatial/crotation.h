#ifndef CUBEX_SPATIAL_CROTATION_H
#define CUBEX_SPATIAL_CROTATION_H

#include <base.h>
#include <clayers.h>
#include <spin.h>
#include <stdexcept>

template <cube_size N>
class CRotation
{
  static_assert( N >= 2 && N <= 7 );

  RotID m_id = 0;

public:
  constexpr CRotation() = default;

  constexpr explicit CRotation( RotID id )
  {
    if ( id > 9 * N )
      throw std::out_of_range( "Invalid rotation ID" );

    m_id = id;
  }

  constexpr CRotation( Axis axis, LayerID layerID, Turn turn )
  {
    if ( int( axis ) < -3 || int( axis ) > 3 || int( axis ) == 0 || layerID >= N )
      throw std::invalid_argument( "Invalid rotation components" );

    if ( axis.reverted() )
    {
      axis = axis.inv();
      layerID = N - 1 - layerID;
      turn = Turn( -int( turn.id() ) );
    }

    if ( turn.id() != 0 )
      m_id = 3 * N * ( int( axis ) - 1 ) + 3 * layerID + turn.id();
  }

  [[nodiscard]] constexpr RotID id() const
  {
    return m_id;
  }

  [[nodiscard]] constexpr bool isEmpty() const
  {
    return m_id == 0;
  }

  [[nodiscard]] constexpr Axis axis() const
  {
    return isEmpty() ? _NA : Axis( ( m_id - 1 ) / ( 3 * N ) + 1 );
  }

  [[nodiscard]] constexpr LayerID layerID() const
  {
    return isEmpty() ? 0 : ( ( m_id - 1 ) / 3 ) % N;
  }

  [[nodiscard]] constexpr Turn turn() const
  {
    return Turn( isEmpty() ? 0 : ( m_id - 1 ) % 3 + 1 );
  }

  [[nodiscard]] constexpr Layers<N> layers() const
  {
    return isEmpty() ? Layers<N>() : Layers<N>( axis(), 1u << layerID() );
  }

  [[nodiscard]] constexpr Spin spin() const
  {
    return isEmpty() ? Spin() : Spin( axis(), turn() );
  }

  [[nodiscard]] constexpr CRotation rotate( Spin spin ) const
  {
    CRotation result;

    if ( !isEmpty() )
      result = CRotation( spin.what( axis() ), layerID(), turn() );

    return result;
  }

  [[nodiscard]] constexpr CRotation inv() const
  {
    CRotation result;

    if ( !isEmpty() )
      result = CRotation( axis(), layerID(), Turn( -int( turn().id() ) ) );

    return result;
  }

  [[nodiscard]] constexpr bool operator==( const CRotation& ) const = default;
};

#endif
