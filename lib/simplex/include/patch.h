#ifndef CUBEX_SIMPLEX_PATCH_H
#define CUBEX_SIMPLEX_PATCH_H

#include "spin.h"
#include "base.h"
#include "bit64set.h"
#include "factorial.h"
#include "binom.h"

#include <array>
#include <span>

// An ordered sequence of at most five distinct Spin IDs.
class Patch
{
  static constexpr SpinSet SpinMask = 0x00FFFFFFu;
  uint32_t m_patchData = 0;

public:
  static constexpr int Capacity = 5;

  constexpr Patch() noexcept = default;

  // Precondition: spins contains at most Capacity valid Spin IDs,
  // and permID is less than factorial(count()).
  constexpr Patch( SpinSet spins, PermID permID = 0 ) noexcept
  {
    assert( ( spins & ~SpinMask ) == 0 );
    assert( BitSet<SpinSet>( spins ).count() <= Capacity );
    assert( permID < factorial( BitSet<SpinSet>( spins ).count() ) );
    m_patchData = spins | ( uint32_t( permID ) << 24 );
  }

  // Precondition: spins contains at most Capacity distinct valid Spin IDs.
  constexpr explicit Patch( std::span<const Spin> spins ) noexcept
  {
    assert( spins.size() <= Capacity );
    BitSet<SpinSet> set;
    for ( const Spin spin : spins )
    {
      assert( spin.id() < 24 && !set.contains( spin.id() ) );
      set.add( spin.id() );
    }

    std::array<int, Capacity> permutation{};
    for ( std::size_t i = 0; i < spins.size(); ++i )
    {
      permutation[i] = set.rank( spins[i].id() );
    }
    const auto code = encodePermutation( std::span<const int>( permutation.data(), spins.size() ) );
    m_patchData = static_cast<SpinSet>( set ) | ( code << 24 );
  }

  [[nodiscard]] constexpr SpinSet spinSet() const noexcept
  {
    return m_patchData & SpinMask;
  }

  [[nodiscard]] constexpr PermID permID() const noexcept
  {
    return static_cast<PermID>( m_patchData >> 24 );
  }

  [[nodiscard]] constexpr int count() const noexcept
  {
    return BitSet<SpinSet>( spinSet() ).count();
  }

  [[nodiscard]] constexpr bool empty() const noexcept
  {
    return m_patchData == 0;
  }

  // Precondition: spins.size() == count().
  constexpr void decode( std::span<Spin> spins ) const noexcept
  {
    assert( spins.size() == static_cast<std::size_t>( count() ) );
    BitSet<SpinSet> set( spinSet() );
    std::array<Spin, Capacity> sorted{};
    std::array<int, Capacity> permutation{};
    for ( std::size_t i = 0; i < spins.size(); ++i )
    {
      sorted[i] = Spin( set.pop() );
    }
    decodePermutation( permID(), std::span<int>( permutation.data(), spins.size() ) );
    for ( std::size_t i = 0; i < spins.size(); ++i )
    {
      spins[i] = sorted[permutation[i]];
    }
  }
  // Precondition: transformed Spin IDs remain distinct.
  [[nodiscard]] constexpr Patch rotate( SpinSet ss, Spin spin ) const noexcept
  {
    assert( ( ss & ~SpinMask ) == 0 );

    const SpinSet source = spinSet();
    const BitSet<SpinSet> affected( source & ss );
    const SpinSet unaffected = source & ~ss;

    const auto transform = [spin]( int id ) -> int { return ( spin * Spin( id ) ).id(); };

    const SpinSet rotated = transform * affected;
    assert( ( rotated & unaffected ) == 0 );

    const SpinSet newSet = rotated | unaffected;
    const BitSet<SpinSet> target( newSet );

    std::array<int, Capacity> sigma{};
    BitSet<SpinSet> remaining( source );

    for ( uint8_t i = 0, id; remaining >> id; ++i )
    {
      const int newID = affected.contains( id ) ? transform( id ) : id;
      sigma[i] = target.rank( newID );
    }

    std::array<int, Capacity> permutation{};
    std::span<int> p( permutation.data(), count() );

    decodePermutation( permID(), p );

    for ( int& index : p )
    {
      index = sigma[index];
    }

    return Patch( newSet, static_cast<PermID>( encodePermutation( p ) ) );
  }

  // Returns a dense, zero-based index for the current element count.
  [[nodiscard]] constexpr PatchID id() const noexcept
  {
    BitSet<SpinSet> remaining( spinSet() );
    PatchID combinationID = 0;

    for ( uint8_t i = 1, id; remaining >> id; ++i )
    {
      combinationID += binom( id, i );
    }

    return combinationID * factorial( count() ) + permID();
  }

  constexpr bool operator==( const Patch& ) const noexcept = default;
};

#endif // CUBEX_SIMPLEX_PATCH_H
