#ifndef CUBEX_SPATIAL_CORBIT_H
#define CUBEX_SPATIAL_CORBIT_H

#include <cposition.h>

template <cube_size N>
class COrbit
{
  PosID m_orbitID;

public:
  constexpr explicit COrbit( const CPosition<N>& pos ) : m_orbitID( pos.id() )
  {
    for ( int i = 1; i < 24; ++i )
    {
      const PosID id = pos.rotate( Spin( i ) ).id();

      if ( id < m_orbitID )
        m_orbitID = id;
    }
  }

  [[nodiscard]] constexpr PosID id() const
  {
    return m_orbitID;
  }

  [[nodiscard]] constexpr bool operator==( const COrbit& ) const = default;
};

#endif
