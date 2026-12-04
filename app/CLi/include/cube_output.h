#ifndef CUBEX_CUBE_OUTPUT_H
#define CUBEX_CUBE_OUTPUT_H
#include <cframework.h>
#include <text_output.h>

namespace cli
{
Color::Modifier color( Axis axis );
Color::Modifier color( Spin spin );
void plot( Spin spin );
std::string colored( Axis axis );
std::string colored( Spin spin );

template <cube_size N>
std::string colored( const Rotate<N>& slice )
{
  return colored( slice.twister() ) + " [" + std::bitset<3 * N>( slice.layers() ).to_string() + "] " +
         colored( slice.spin() );
}

template <cube_size N>
void printLine( const CFrame<N>& frame, const Spin spin, const size_t line )
{
  for ( size_t x = 0; x < N; ++x )
  {
    const auto state = frame.whatIs( Coords<N>( x, line, N - 1 ) * spin );
    plot( state * spin.inv() );
  }
  clog_( " " );
}

template <cube_size N>
void print( const CFrame<N>& frame )
{
  for ( size_t line = 0; line < N; ++line )
  {
    clog_( std::string( 2 * N + 1, ' ' ) );
    printLine( frame, Spin( _X, 1 ), N - 1 - line );
    NL();
  }
  NL();
  for ( size_t line = 0; line < N; ++line )
  {
    printLine( frame, Spin( _Y, 1 ), N - 1 - line );
    printLine( frame, Spin( _Y, 0 ), N - 1 - line );
    printLine( frame, Spin( _Y, 3 ), N - 1 - line );
    printLine( frame, Spin( _Y, 2 ), N - 1 - line );
    NL();
  }
  NL();
  for ( size_t line = 0; line < N; ++line )
  {
    clog_( std::string( 2 * N + 1, ' ' ) );
    printLine( frame, Spin( _X, 3 ), N - 1 - line );
    NL();
  }
  NL();
}

} // namespace cli
#endif // CUBEX_CUBE_OUTPUT_H
