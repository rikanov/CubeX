#ifndef CUBEX_CFRAMEWORK_H
#define CUBEX_CFRAMEWORK_H

#include <cposition.h>
#include <array>
#include <rubikview.h>
#include <memory>
#include <stdexcept>

template <cube_size N>
class CFrame
{
  std::array<uint8_t, N * N * N> m_viewArray{};
  std::unique_ptr<RubikView> m_view3D;

protected:
  using Frame = std::array<CPosition<N>, N * N * N>;

  Frame m_frame;

  void init();

  CPosition<N> whereIs( const Coords<N>& pos ) const;
  Spin whatIs( const Coords<N>& pos ) const;
  void printLine( const Spin spin, const size_t line ) const;

public:
  CFrame()
  {
    init();
  }
  CFrame( const CFrame& ) = delete;
  CFrame& operator=( const CFrame& ) = delete;
  CFrame( CFrame&& ) = delete;
  CFrame& operator=( CFrame&& ) = delete;

  void operator<<( const Rotate<N>& slice );
  void print() const;
  void view3D();
  void runView3D()
  {
    if ( m_view3D )
    {
      m_view3D->run();
      closeView3D();
    }
  }
  void closeView3D()
  {
    m_view3D.reset();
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
  all_spin( spin )
  {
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

  if ( m_view3D )
    m_view3D->rotate( spin, static_cast<Layer>( layer ) );

  for ( auto& pos : m_frame )
    pos *= slice;
}

template <cube_size N>
void CFrame<N>::printLine( const Spin spin, const size_t line ) const
{
  for ( size_t x = 0; x < N; ++x )
  {
    const auto state = whatIs( Coords<N>( x, line, N - 1 ) * spin );
    ( state * spin.inv() ).plot();
  }
  clog_( " " );
}

template <cube_size N>
void CFrame<N>::print() const
{
  for ( size_t line = 0; line < N; ++line )
  {
    clog_( std::string( 2 * N + 1, ' ' ) );
    printLine( Spin( _X, 1 ), N - 1 - line );
    NL();
  }
  NL();
  for ( size_t line = 0; line < N; ++line )
  {
    printLine( Spin( _Y, 1 ), N - 1 - line );
    printLine( Spin( _Y, 0 ), N - 1 - line );
    printLine( Spin( _Y, 3 ), N - 1 - line );
    printLine( Spin( _Y, 2 ), N - 1 - line );
    NL();
  }
  NL();
  for ( size_t line = 0; line < N; ++line )
  {
    clog_( std::string( 2 * N + 1, ' ' ) );
    printLine( Spin( _X, 3 ), N - 1 - line );
    NL();
  }
  NL();
}

template <cube_size N>
void CFrame<N>::view3D()
{
  if ( m_view3D )
  {
    return;
  }
  for ( const auto& pos : m_frame )
    m_viewArray[pos.coords().id()] = pos.state().id();

  m_view3D = std::make_unique<RubikView>( N, m_viewArray );
  m_view3D->setMode( RubikView::Mode::Demo );
}

#endif // CUBEX_CFRAMEWORK_H
