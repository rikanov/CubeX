#ifndef CUBEX_SPATIAL_CPOSITION_H
#define CUBEX_SPATIAL_CPOSITION_H

#include <cposition_lookup.h>
#include <crotation.h>

template <cube_size N>
class CPosition
{
  static constexpr CPositionLookUp<N> LookUp{};

  PosID m_id = 0;
  Spin m_spin;

public:
  constexpr CPosition() = default;

  constexpr explicit CPosition( PosID id, Spin spin = Spin() ) : m_id( id ), m_spin( spin )
  {
    assert( id < N * N * N );
  }

  [[nodiscard]] constexpr PosID id() const
  {
    return m_id;
  }

  [[nodiscard]] constexpr Spin state() const
  {
    return m_spin;
  }

  [[nodiscard]] constexpr Layers<N> layers() const
  {
    return LookUp.layers( m_id );
  }

  [[nodiscard]] constexpr CPosition rotate( Spin spin ) const
  {
    return CPosition( LookUp.rotate( spin, m_id ), spin * m_spin );
  }

  [[nodiscard]] constexpr CPosition rotate( const CRotation<N>& rot ) const
  {
    CPosition result = *this;

    if ( !( this->layers() & rot.layers() ).isEmpty() )
      result = rotate( rot.spin() );

    return result;
  }
};

#endif // CUBEX_SPATIAL_CPOSITION_H
