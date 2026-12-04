#ifndef ___CUBLET_COORDINATES__H
#define ___CUBLET_COORDINATES__H

#include <spin.h>
#include <bit64set.h>

#define cube_positions( x, y, z, N )                                                                                   \
  for ( size_t x = 0; x < N; ++x )                                                                                     \
    for ( size_t y = 0; y < N; ++y )                                                                                   \
      for ( size_t z = 0; z < N; ++z )

template <cube_size N>
class Coords
{
  BitSet<uint32_t> m_layers;

public:
  constexpr Coords();
  constexpr Coords( const uint8_t x, const uint8_t y, const uint8_t z );
  constexpr Coords( const size_t id );

  constexpr Coords( const Coords& ) = default;
  constexpr Coords( Coords&& ) = default;
  constexpr Coords& operator=( const Coords& ) = default;

  constexpr Coords operator*( const Spin& ) const;

  constexpr size_t id() const;
  constexpr size_t layers() const;
  constexpr size_t coord( const Axis ) const;
  std::string str() const;
};

template <cube_size N>
constexpr Coords<N>::Coords() : m_layers( 0 )
{
  m_layers.add( N * 0 );
  m_layers.add( N * 1 );
  m_layers.add( N * 2 );
}

template <cube_size N>
constexpr Coords<N>::Coords( const uint8_t x, const uint8_t y, const uint8_t z ) : m_layers( 0 )
{
  m_layers.add( x + N * 0 );
  m_layers.add( y + N * 1 );
  m_layers.add( z + N * 2 );
}

template <cube_size N>
constexpr Coords<N>::Coords( const size_t id ) : Coords( id % N, ( id / N ) % N, id / ( N * N ) )
{
}

template <cube_size N>
constexpr Coords<N> Coords<N>::operator*( const Spin& spin ) const
{
  return Coords<N>( coord( spin.what( _X ) ), coord( spin.what( _Y ) ), coord( spin.what( _Z ) ) );
}

template <cube_size N>
constexpr size_t Coords<N>::layers() const
{
  return static_cast<uint32_t>( m_layers );
}

// Hardveres bit-keresés (on-the-fly), m_id tárolása nélkül
template <cube_size N>
constexpr size_t Coords<N>::id() const
{
  const uint32_t val = static_cast<uint32_t>( m_layers );
  const uint32_t mask = ( 1U << N ) - 1;

  const size_t x = __builtin_ctz( val & mask );
  const size_t y = __builtin_ctz( val & ( mask << N ) ) - N;
  const size_t z = __builtin_ctz( val & ( mask << ( 2 * N ) ) ) - 2 * N;

  return x + N * y + N * N * z;
}

// Koordináták visszanyerése maszkolással és ctz-vel
template <size_t N>
constexpr size_t Coords<N>::coord( const Axis axis ) const
{
  const uint32_t val = static_cast<uint32_t>( m_layers );
  const uint32_t mask = ( 1U << N ) - 1;

  const size_t x = __builtin_ctz( val & mask );
  const size_t y = __builtin_ctz( val & ( mask << N ) ) - N;
  const size_t z = __builtin_ctz( val & ( mask << ( 2 * N ) ) ) - 2 * N;

  switch ( axis )
  {
    case _X:
      return x;
    case _X.inv():
      return N - 1 - x;

    case _Y:
      return y;
    case _Y.inv():
      return N - 1 - y;

    case _Z:
      return z;
    case _Z.inv():
      return N - 1 - z;

    default:
      return 0;
  }
}

template <cube_size N>
std::string Coords<N>::str() const
{
  std::string result( "< " );
  for ( int i : { 1, 2, 3 } )
  {
    const auto value = coord( i );
    if ( value < 10 )
      result += ' ';
    result += std::to_string( value );
    result += " ";
  }
  result += " >";
  return result;
}

template <cube_size N>
std::ostream& operator<<( std::ostream& os, const Coords<N>& coords )
{
  return os << coords.str();
}
#endif //  ! ___CUBLET_COORDINATES__H
