#ifndef CUBEX_TEST_REFERENCE_ORIENTATION_H
#define CUBEX_TEST_REFERENCE_ORIENTATION_H

namespace reference
{

constexpr int Orientations[24][3] = {
    { 1, 2, 3 },   { 2, 1, -3 },   { 3, 2, -1 },   { 1, 3, -2 },   { 2, 3, 1 },   { 3, 1, 2 },

    { -1, 2, -3 }, { -2, 1, 3 },   { -3, 2, 1 },   { -1, 3, 2 },   { -2, 3, -1 }, { -3, 1, -2 },

    { 1, -2, -3 }, { 2, -1, 3 },   { 3, -2, 1 },   { 1, -3, 2 },   { 2, -3, -1 }, { 3, -1, -2 },

    { -1, -2, 3 }, { -2, -1, -3 }, { -3, -2, -1 }, { -1, -3, -2 }, { -2, -3, 1 }, { -3, -1, 2 } };

constexpr int image( int id, int axis )
{
  if ( axis > 0 )
    return Orientations[id][axis - 1];

  if ( axis < 0 )
    return -Orientations[id][-axis - 1];

  return 0;
}

constexpr int compose( int p, int q )
{
  for ( int id = 0; id < 24; ++id )
  {
    if ( image( id, 1 ) == image( p, image( q, 1 ) ) && image( id, 2 ) == image( p, image( q, 2 ) ) &&
         image( id, 3 ) == image( p, image( q, 3 ) ) )
      return id;
  }

  return -1;
}

} // namespace reference

#endif
