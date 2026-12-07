#include <spin_lookup.h>
#include "../core/reference_orientation.h"

namespace
{
constexpr SpinLookUp Lookup( 0 );

constexpr bool referenceQuarterTurn( int axis, int id )
{
  constexpr int images[4][3] = { { 1, 2, 3 }, { 1, 3, -2 }, { -3, 2, 1 }, { 2, -1, 3 } };

  return reference::image( id, 1 ) == images[axis][0] && reference::image( id, 2 ) == images[axis][1] &&
         reference::image( id, 3 ) == images[axis][2];
}

constexpr int referenceTwist( int axis, int turn )
{
  if ( axis < 0 )
  {
    axis = -axis;
    turn = ( 4 - turn ) % 4;
  }

  int quarter = -1;
  int result = 0;

  for ( int id = 0; id < 24; ++id )
  {
    if ( referenceQuarterTurn( axis, id ) )
    {
      quarter = id;
      break;
    }
  }

  if ( quarter < 0 )
    result = -1;
  else
    for ( int t = 0; t < turn; ++t )
      result = reference::compose( result, quarter );

  return result;
}

constexpr bool testComposition()
{
  bool result = true;

  for ( int p = 0; p < 24 && result; ++p )
    for ( int q = 0; q < 24 && result; ++q )
      result = Lookup( p, q ) == reference::compose( p, q );

  return result;
}

constexpr bool testIdentity()
{
  bool result = true;

  for ( int id = 0; id < 24 && result; ++id )
    result = Lookup( id, 0 ) == id && Lookup( 0, id ) == id;

  return result;
}

constexpr bool testInverse()
{
  bool result = true;

  for ( int id = 0; id < 24 && result; ++id )
  {
    const auto inverse = Lookup.inv( id );

    result = inverse < 24 && reference::compose( id, inverse ) == 0 && reference::compose( inverse, id ) == 0;
  }

  return result;
}

constexpr bool testAssociativity()
{
  bool result = true;

  for ( int p = 0; p < 24 && result; ++p )
    for ( int q = 0; q < 24 && result; ++q )
      for ( int r = 0; r < 24 && result; ++r )
        result = Lookup( Lookup( p, q ), r ) == Lookup( p, Lookup( q, r ) );

  return result;
}

constexpr bool testTwist()
{
  bool result = true;

  for ( int axis = -3; axis < 4 && result; ++axis )
    for ( int turn = 0; turn < 4 && result; ++turn )
      result = Lookup.twist( Axis( axis ), Turn( turn ) ) == referenceTwist( axis, turn );

  return result;
}

constexpr bool testTwistClassification()
{
  bool result = true;

  for ( int id = 0; id < 24 && result; ++id )
  {
    int expectedAxis = 0;
    int expectedTurn = 0;

    for ( int axis = 1; axis < 4; ++axis )
      for ( int turn = 1; turn < 4; ++turn )
      {
        if ( referenceTwist( axis, turn ) == id )
        {
          expectedAxis = axis;
          expectedTurn = turn;
        }
      }

    result = Lookup.twister( id ) == expectedAxis && Lookup.turn( id ).id() == expectedTurn;
  }

  return result;
}
} // namespace

static_assert( testComposition(), "Spin composition failed." );
static_assert( testIdentity(), "Spin identity failed." );
static_assert( testInverse(), "Spin inverse failed." );
static_assert( testAssociativity(), "Spin associativity failed." );
static_assert( testTwist(), "Spin twist failed." );
static_assert( testTwistClassification(), "Spin classification failed." );

int main()
{
  return 0;
}
