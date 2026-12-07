#ifndef CUBEX_SIMPLEX_SPIN_H
#define CUBEX_SIMPLEX_SPIN_H

#include <spin_lookup.h>
#include <cassert>
#include <cstdint>
#include <ostream>
#include <string>

class Spin
{
  static constexpr SpinLookUp LookUp = 0;

  uint8_t m_id;

public:
  constexpr Spin() : m_id( 0 )
  {
  }

  constexpr explicit Spin( int cid ) : m_id( cid )
  {
    assert( cid >= 0 && cid < 24 );
  }

  constexpr Spin( const Axis axis, const Turn turn ) : m_id( LookUp.twist( axis, turn ) )
  {
  }

  constexpr bool operator==( const Spin spin ) const
  {
    return spin.m_id == m_id;
  }

  constexpr Spin operator*( const Spin& spin ) const
  {
    return Spin( LookUp( m_id, spin.m_id ) );
  }

  constexpr void operator*=( const Spin& spin )
  {
    m_id = LookUp( m_id, spin.m_id );
  }

  constexpr Spin operator|( const Spin& spin ) const
  {
    return spin.inv() * *this * spin;
  }

  constexpr Spin inv() const
  {
    return Spin( LookUp.inv( m_id ) );
  }

  constexpr uint8_t id() const
  {
    return m_id;
  }

  std::string str() const;

  constexpr Axis what( const Axis axis ) const
  {
    return Perm3( m_id ).whatIs( axis );
  }

  constexpr Axis where( const Axis axis ) const
  {
    return Perm3( LookUp.inv( m_id ) ).whatIs( axis );
  }

  constexpr Axis twister() const
  {
    return LookUp.twister( m_id );
  }

  constexpr Turn turn() const
  {
    return LookUp.turn( m_id );
  }
};

std::ostream& operator<<( std::ostream&, const Spin& );

#endif // CUBEX_SIMPLEX_SPIN_H
