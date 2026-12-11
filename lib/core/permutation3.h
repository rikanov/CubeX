#ifndef CUBEX_CORE_PERMUTATION3_H
#define CUBEX_CORE_PERMUTATION3_H

#include <axis.h>
#include <base.h>
#include <cstdint>

class Perm3
{
  static constexpr Axis Permutations[6][4] = { { 0, 1, 2, 3 }, { 0, 2, 1, 3 }, { 0, 3, 2, 1 },
                                               { 0, 1, 3, 2 }, { 0, 2, 3, 1 }, { 0, 3, 1, 2 } };

  Axis m_perm[4] = {};

public:
  constexpr Perm3();
  constexpr explicit Perm3( std::uint8_t id );
  [[nodiscard]] constexpr std::size_t id() const;

  [[nodiscard]] constexpr Perm3 operator*( const Perm3& twist ) const;

  [[nodiscard]] constexpr Axis whatIs( Axis axis ) const;
  [[nodiscard]] constexpr Axis operator[]( Axis axis ) const;
};

// include constexpr source
#include "permutation3.inl"
#endif // CUBEX_CORE_PERMUTATION3_H
