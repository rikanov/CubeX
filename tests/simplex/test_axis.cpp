
#include <axis.h>

#include <iostream>
#include <sstream>

namespace
{

constexpr bool testInversion()
{
  for ( int i = -3; i <= 3; ++i )
  {
    Axis a( i );

    if ( a.inv() != -i )
      return false;

    if ( a.inv().inv() != a )
      return false;

    a.invert();

    if ( a != -i )
      return false;
  }

  return true;
}

constexpr bool testAnticommutativity()
{
  for ( int i = -3; i <= 3; ++i )
    for ( int j = -3; j <= 3; ++j )
    {
      const Axis a( i ), b( j );

      if ( a * b != ( b * a ).inv() )
        return false;
    }

  return true;
}

constexpr bool testParallelProduct()
{
  for ( int i = -3; i <= 3; ++i )
  {
    const Axis a( i );

    if ( a * a != _NA || a * a.inv() != _NA )
      return false;
  }

  return true;
}

constexpr bool testZeroProduct()
{
  for ( int i = -3; i <= 3; ++i )
  {
    const Axis a( i );

    if ( a * _NA != _NA || _NA * a != _NA )
      return false;
  }

  return true;
}

constexpr bool testSignCompatibility()
{
  for ( int i = -3; i <= 3; ++i )
    for ( int j = -3; j <= 3; ++j )
    {
      const Axis a( i ), b( j );

      if ( a.inv() * b != ( a * b ).inv() )
        return false;

      if ( a * b.inv() != ( a * b ).inv() )
        return false;
    }

  return true;
}

constexpr bool testCyclicProduct()
{
  return _X * _Y == _Z && _Y * _Z == _X && _Z * _X == _Y;
}

constexpr bool testRepresentation()
{
  constexpr char expected[] = "FUR LDB";

  if ( Axis() != _NA )
    return false;

  for ( int i = -3; i <= 3; ++i )
  {
    const Axis a( i );

    if ( int( a ) != i )
      return false;

    if ( a.reverted() != ( i < 0 ) )
      return false;

    if ( a.facet() != expected[i + 3] )
      return false;
  }

  return true;
}

bool testStreamOutput()
{
  constexpr char expected[] = "FUR LDB";

  for ( int i = -3; i <= 3; ++i )
  {
    std::ostringstream stream;
    stream << Axis( i );

    if ( stream.str() != std::string( 1, expected[i + 3] ) )
    {
      std::cerr << "Axis stream output failed: " << i << '\n';
      return false;
    }
  }

  return true;
}

} // namespace

static_assert( testInversion(), "Axis inversion failed" );
static_assert( testAnticommutativity(), "Axis anticommutativity failed" );
static_assert( testParallelProduct(), "Axis parallel product failed" );
static_assert( testZeroProduct(), "Axis zero product failed" );
static_assert( testSignCompatibility(), "Axis sign compatibility failed" );
static_assert( testCyclicProduct(), "Axis cyclic product failed" );
static_assert( testRepresentation(), "Axis representation failed" );

int main()
{
  return testStreamOutput() ? 0 : 1;
}
