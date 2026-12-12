#include <permutation3.h>
#include "../reference_orientation.h"

namespace
{

constexpr bool testRepresentation()
{
  if ( Perm3().id() != 0 )
    return false;

  for ( int id = 0; id < 24; ++id )
  {
    const Perm3 p( id );

    if ( p.id() != id )
      return false;

    for ( int axis = -3; axis <= 3; ++axis )
    {
      const int expected = reference::image( id, axis );

      if ( p.whatIs( Axis( axis ) ) != expected )
        return false;

      if ( p[Axis( axis )] != expected )
        return false;
    }
  }

  return true;
}

constexpr bool testModulo()
{
  for ( int id = 0; id < 256; ++id )
    if ( Perm3( id ).id() != id % 24 )
      return false;

  return true;
}

constexpr bool testComposition()
{
  for ( int i = 0; i < 24; ++i )
    for ( int j = 0; j < 24; ++j )
    {
      const Perm3 p( i ), q( j );
      const Perm3 result = p * q;

      const int expected = reference::compose( i, j );

      if ( expected < 0 || result.id() != expected )
        return false;

      for ( int axis = -3; axis <= 3; ++axis )
        if ( result[Axis( axis )] != reference::image( expected, axis ) )
          return false;
    }

  return true;
}

} // namespace

static_assert( testRepresentation(), "Perm3 representation failed" );
static_assert( testModulo(), "Perm3 modulo encoding failed" );
static_assert( testComposition(), "Perm3 composition failed" );

int main()
{
  return 0;
}
