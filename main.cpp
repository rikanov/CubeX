#include <cframework.h>
#include <rubikview.h>

template <cube_size N>
constexpr inline size_t reverse( uint8_t m_id )
{
  return ( ( m_id * 0x80200802ULL ) & 0x0884422110ULL ) * 0x0101010101ULL >> ( 40 - N );
}

int main( int argc, char** argv )
{
  BitSet<uint32_t> bs_test( 65535 );
  clog( bs_test );

  clog( Spin( _X, 1 ), '|', Spin( _Z, 3 ), " = ", Spin( _X, 1 ) | Spin( _Z, 3 ) );
  clog( Spin( _Z, 3 ), '|', Spin( _X, 1 ), " = ", Spin( _Z, 3 ) | Spin( _X, 1 ) );
  CFrame<4> frame;
  frame.print();
  Rotate<4> a( 1, 1 );

  frame.view3D();
  DEBUG( "first test" )
  clog( a );
  frame << a;
  frame.print();
  clog( a * Spin( _Z, 3 ), a * Spin( _Z, 1 ) );
  frame << ( a * Spin( _Z, 3 ) );
  frame.print();
  ERROR( "test error output" );

  frame.runView3D();
  return 0;
}
