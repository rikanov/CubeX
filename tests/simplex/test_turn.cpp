#include <turn.h>
#include <iostream>
#include <sstream>
#include <string>

namespace
{
constexpr bool testNormalization()
{
  bool result = true;

  for ( int id = -128; id <= 127 && result; ++id )
  {
    const int normalized = Turn( id ).id();

    result = normalized >= 0 && normalized < 4 && ( id - normalized ) % 4 == 0;
  }

  return result;
}

constexpr bool testRepresentation()
{
  if ( Turn().id() != 0 )
    return false;

  for ( int i = 0; i < 4; ++i )
    if ( Turn( i ).id() != i )
      return false;

  return true;
}

constexpr bool testAddition()
{
  constexpr int expected[4][4] = { { 0, 1, 2, 3 }, { 1, 2, 3, 0 }, { 2, 3, 0, 1 }, { 3, 0, 1, 2 } };

  for ( int i = 0; i < 4; ++i )
    for ( int j = 0; j < 4; ++j )
      if ( ( Turn( i ) + Turn( j ) ).id() != expected[i][j] )
        return false;

  return true;
}

constexpr bool testIdentity()
{
  for ( int i = 0; i < 4; ++i )
  {
    const Turn a( i );

    if ( ( a + Turn() ).id() != i )
      return false;

    if ( ( Turn() + a ).id() != i )
      return false;
  }

  return true;
}

constexpr bool testInverse()
{
  constexpr int inverse[] = { 0, 3, 2, 1 };

  for ( int i = 0; i < 4; ++i )
  {
    const Turn a( i ), b( inverse[i] );

    if ( ( a + b ).id() != 0 )
      return false;

    if ( ( b + a ).id() != 0 )
      return false;
  }

  return true;
}

constexpr bool testCommutativity()
{
  for ( int i = 0; i < 4; ++i )
    for ( int j = 0; j < 4; ++j )
    {
      const Turn a( i ), b( j );

      if ( ( a + b ).id() != ( b + a ).id() )
        return false;
    }

  return true;
}

constexpr bool testAssociativity()
{
  for ( int i = 0; i < 4; ++i )
    for ( int j = 0; j < 4; ++j )
      for ( int k = 0; k < 4; ++k )
      {
        const Turn a( i ), b( j ), c( k );

        if ( ( ( a + b ) + c ).id() != ( a + ( b + c ) ).id() )
          return false;
      }

  return true;
}

bool testStreamOutput()
{
  for ( int i = 0; i < 4; ++i )
  {
    std::ostringstream stream;
    stream << Turn( i );

    if ( stream.str() != std::to_string( i ) )
    {
      std::cerr << "Turn stream output failed: " << i << '\n';
      return false;
    }
  }

  return true;
}

} // namespace

static_assert( testNormalization(), "Turn normalization failed." );
static_assert( testRepresentation(), "Turn representation failed" );
static_assert( testAddition(), "Turn addition failed" );
static_assert( testIdentity(), "Turn identity failed" );
static_assert( testInverse(), "Turn inverse failed" );
static_assert( testCommutativity(), "Turn commutativity failed" );
static_assert( testAssociativity(), "Turn associativity failed" );

int main()
{
  return testStreamOutput() ? 0 : 1;
}
