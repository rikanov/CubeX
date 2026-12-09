#ifndef CUBEX_CFRAMEWORK_H
#define CUBEX_CFRAMEWORK_H

#include <cposition.h>
#include <array>
#include <stdexcept>

template <cube_size N>
class CFrame
{
  using Frame = std::array<CPosition<N>, N * N * N>;
  Frame m_frame;
  void init();

public:
  CFrame()
  {
    init();
  }
  CPosition<N> whereIs( const Coords<N>& pos ) const;
  Spin whatIs( const Coords<N>& pos ) const;
  void operator<<( const Rotate<N>& slice );
  std::array<uint8_t, N * N * N> snapshot() const
  {
    std::array<uint8_t, N * N * N> result{};
    for ( const auto& pos : m_frame )
      result[pos.coords().id()] = pos.state().id();
    return result;
  }
};

template <cube_size N>
void CFrame<N>::init()
{
  cube_positions( x, y, z, N ) m_frame[Coords<N>( x, y, z ).id()] = CPosition<N>( x, y, z );
}

template <cube_size N>
CPosition<N> CFrame<N>::whereIs( const Coords<N>& pos ) const
{
  return m_frame[pos.id()];
}

template <cube_size N>
Spin CFrame<N>::whatIs( const Coords<N>& pos ) const
{
  for ( int id = 0; id < 24; ++id )
  {
    const Spin spin( id );
    if ( whereIs( pos * spin ).state() == spin.inv() )
    {
      return spin.inv();
    }
  }
  return Spin( 0 );
}

template <cube_size N>
void CFrame<N>::operator<<( const Rotate<N>& slice )
{
  const Spin spin = slice.spin();
  if ( spin.id() >= 24 )
    throw std::invalid_argument( "invalid spin id" );
  if ( spin.id() == 0 )
    return;
  if ( spin.twister() == _NA )
    throw std::invalid_argument( "invalid rotation spin" );
  const auto layer = slice.layer();
  const std::size_t validMask = ( std::size_t{ 1 } << N ) - 1;
  if ( layer & ~validMask )
    throw std::invalid_argument( "invalid layer mask" );
  if ( !layer )
    return;

  for ( auto& pos : m_frame )
    pos *= slice;
}

#endif // CUBEX_CFRAMEWORK_H
