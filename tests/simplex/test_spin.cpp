#include <spin.h>
#include "../core/reference_orientation.h"

#include <iostream>
#include <sstream>
#include <string>
#include <type_traits>
#include <utility>

namespace
{
constexpr int referenceInverse( int id )
{
  int result = -1;

  for ( int q = 0; q < 24; ++q )
  {
    if ( reference::compose( id, q ) == 0 )
    {
      result = q;
      break;
    }
  }

  return result;
}

constexpr int referenceTwist( int axis, int turn )
{
  constexpr int quarters[] = { 0, 3, 8, 13 };

  if ( axis < 0 )
  {
    axis = -axis;
    turn = ( 4 - turn ) % 4;
  }

  int result = 0;

  for ( int t = 0; t < turn; ++t )
    result = reference::compose( result, quarters[axis] );

  return result;
}

constexpr bool testConstructors()
{
  bool result = Spin().id() == 0;

  for ( int id = 0; id < 24 && result; ++id )
    result = Spin( id ).id() == id;

  for ( int axis = -3; axis <= 3 && result; ++axis )
    for ( int turn = 0; turn < 4 && result; ++turn )
      result = Spin( Axis( axis ), Turn( turn ) ).id() == referenceTwist( axis, turn );

  return result;
}

constexpr bool testEquality()
{
  bool result = true;

  for ( int p = 0; p < 24 && result; ++p )
    for ( int q = 0; q < 24 && result; ++q )
      result = ( Spin( p ) == Spin( q ) ) == ( p == q );

  return result;
}

constexpr bool testComposition()
{
  bool result = true;

  for ( int p = 0; p < 24 && result; ++p )
    for ( int q = 0; q < 24 && result; ++q )
      result = ( Spin( p ) * Spin( q ) ).id() == reference::compose( p, q );

  return result;
}

constexpr bool testCompoundComposition()
{
  bool result = true;

  for ( int p = 0; p < 24 && result; ++p )
  {
    for ( int q = 0; q < 24 && result; ++q )
    {
      Spin spin( p );
      spin *= Spin( q );

      result = spin.id() == reference::compose( p, q );
    }
  }

  return result;
}

constexpr bool testInverse()
{
  bool result = true;

  for ( int id = 0; id < 24 && result; ++id )
    result = Spin( id ).inv().id() == referenceInverse( id );

  return result;
}

constexpr bool testConjugation()
{
  bool result = true;

  for ( int q = 0; q < 24 && result; ++q )
  {
    const int inverse = referenceInverse( q );

    for ( int p = 0; p < 24 && result; ++p )
    {
      const int expected = reference::compose( reference::compose( inverse, p ), q );

      result = ( Spin( p ) | Spin( q ) ).id() == expected;
    }
  }

  return result;
}

// Verify the automorphism property for a fixed conjugating
// orientation to keep each constant evaluation bounded.
constexpr bool testConjugationAutomorphism( int k )
{
  bool result = true;

  const Spin r( k );

  for ( int i = 0; i < 24 && result; ++i )
    for ( int j = 0; j < 24 && result; ++j )
    {
      const Spin p( i );
      const Spin q( j );

      result = ( ( p * q ) | r ) == ( ( p | r ) * ( q | r ) );
    }

  return result;
}

// Evaluate each conjugating orientation independently
// to avoid compiler-specific constexpr step limits.
template <int... Ids>
constexpr bool testAllConjugations( std::integer_sequence<int, Ids...> )
{
  return ( std::bool_constant<testConjugationAutomorphism( Ids )>::value && ... );
}

constexpr bool testWhat()
{
  bool result = true;

  for ( int id = 0; id < 24 && result; ++id )
    for ( int axis = -3; axis <= 3 && result; ++axis )
      result = Spin( id ).what( Axis( axis ) ) == reference::image( id, axis );

  return result;
}

constexpr bool testWhere()
{
  bool result = true;

  for ( int id = 0; id < 24 && result; ++id )
  {
    const int inverse = referenceInverse( id );

    for ( int axis = -3; axis <= 3 && result; ++axis )
      result = Spin( id ).where( Axis( axis ) ) == reference::image( inverse, axis );
  }

  return result;
}

constexpr bool testTwistClassification()
{
  bool result = true;

  for ( int id = 0; id < 24 && result; ++id )
  {
    int expectedAxis = 0;
    int expectedTurn = 0;

    for ( int axis = 1; axis <= 3; ++axis )
      for ( int turn = 1; turn < 4; ++turn )
      {
        if ( referenceTwist( axis, turn ) == id )
        {
          expectedAxis = axis;
          expectedTurn = turn;
        }
      }

    const Spin spin( id );

    result = spin.twister() == expectedAxis && spin.turn().id() == expectedTurn;
  }

  return result;
}

std::string referenceString( int id )
{
  constexpr char facets[] = "FUR LDB";

  std::string result;

  for ( int axis = -1; axis >= -3; --axis )
    result += facets[3 + reference::image( id, axis )];

  result += '(';

  if ( id < 10 )
    result += ' ';

  result += std::to_string( id );
  result += ')';

  return result;
}

bool testString()
{
  bool result = true;

  for ( int id = 0; id < 24 && result; ++id )
    result = Spin( id ).str() == referenceString( id );

  return result;
}

bool testStream()
{
  bool result = true;

  for ( int id = 0; id < 24 && result; ++id )
  {
    std::ostringstream stream;
    stream << Spin( id );

    result = stream.str() == referenceString( id );
  }

  return result;
}
} // namespace

static_assert( testConstructors(), "Spin construction failed." );
static_assert( testEquality(), "Spin equality failed." );
static_assert( testComposition(), "Spin composition failed." );
static_assert( testCompoundComposition(), "Spin compound composition failed." );
static_assert( testInverse(), "Spin inverse failed." );
static_assert( testConjugation(), "Spin conjugation failed." );
static_assert( testAllConjugations( std::make_integer_sequence<int, 24>{} ), "Spin conjugation automorphism failed." );
static_assert( testWhat(), "Spin what failed." );
static_assert( testWhere(), "Spin where failed." );
static_assert( testTwistClassification(), "Spin classification failed." );

int main()
{
  const bool stringPassed = testString();
  const bool streamPassed = testStream();

  if ( !stringPassed )
    std::cerr << "Spin string representation failed.\n";

  if ( !streamPassed )
    std::cerr << "Spin stream representation failed.\n";

  return stringPassed && streamPassed ? 0 : 1;
}
