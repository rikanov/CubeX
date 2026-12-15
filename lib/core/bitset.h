#ifndef CUBEX_CORE_BITSET_H
#define CUBEX_CORE_BITSET_H

#include <bit>
#include <cassert>
#include <cstddef>
#include <concepts>
#include <utility>
#include <cstdint>
#include <initializer_list>
#include <limits>
#include <ostream>
#include <type_traits>

template <typename Type>
class BitSet
{
  static_assert( std::is_same_v<Type, std::uint16_t> || std::is_same_v<Type, std::uint32_t> ||
                 std::is_same_v<Type, std::uint64_t> );

  Type m_data = 0;

public:
  static constexpr std::size_t Capacity = std::numeric_limits<Type>::digits;

  constexpr BitSet() noexcept = default;
  constexpr BitSet( Type data ) noexcept : m_data( data )
  {
  }

  constexpr BitSet( std::initializer_list<std::size_t> bits ) noexcept
  {
    for ( auto bit : bits )
    {
      add( bit );
    }
  }

  constexpr operator Type&() noexcept
  {
    return m_data;
  }

  constexpr operator const Type&() const noexcept
  {
    return m_data;
  }

  [[nodiscard]] constexpr bool empty() const noexcept
  {
    return m_data == 0;
  }

  [[nodiscard]] constexpr int count() const noexcept
  {
    return std::popcount( m_data );
  }

  // Precondition for bit-index operations: bit < Capacity.
  [[nodiscard]] constexpr bool contains( std::size_t bit ) const noexcept
  {
    assert( bit < Capacity );
    return ( m_data & ( std::uint64_t( 1 ) << bit ) ) != 0;
  }

  // Returns the number of set bits below the given bit index.
  [[nodiscard]] constexpr int rank( std::size_t bit ) const noexcept
  {
    assert( bit < Capacity );
    const Type mask = static_cast<Type>( ( std::uint64_t( 1 ) << bit ) - 1 );
    return std::popcount( static_cast<Type>( m_data & mask ) );
  }

  // Returns the image of the set under the given mapping.
  template <typename F>
    requires std::invocable<F&, int> && std::same_as<std::invoke_result_t<F&, int>, int>
  [[nodiscard]] constexpr BitSet map( F func ) const
  {
    BitSet source( *this );
    BitSet result;
    while ( !source.empty() )
    {
      const int bit = func( static_cast<int>( source.pop() ) );
      assert( bit >= 0 && static_cast<std::size_t>( bit ) < Capacity );
      result.add( static_cast<std::size_t>( bit ) );
    }
    return result;
  }

  template <typename F>
    requires std::invocable<F&, int> && std::same_as<std::invoke_result_t<F&, int>, int>
  [[nodiscard]] friend constexpr BitSet operator*( F func, const BitSet& set )
  {
    return set.map( std::move( func ) );
  }

  [[nodiscard]] constexpr bool isLowBound( std::uint8_t id ) const noexcept
  {
    return empty() || std::countr_zero( m_data ) >= id;
  }

  [[nodiscard]] constexpr bool isHighBound( std::uint8_t id ) const noexcept
  {
    return std::bit_width( m_data ) <= static_cast<int>( id ) + 1;
  }

  constexpr void add( std::size_t bit ) noexcept
  {
    assert( bit < Capacity );
    m_data |= static_cast<Type>( std::uint64_t( 1 ) << bit );
  }

  constexpr void remove( std::size_t bit ) noexcept
  {
    assert( bit < Capacity );
    m_data &= static_cast<Type>( ~( std::uint64_t( 1 ) << bit ) );
  }

  // Precondition: the set is not empty.
  constexpr std::uint8_t pop() noexcept
  {
    assert( !empty() );
    const auto next = std::countr_zero( m_data );
    m_data &= m_data - 1;
    return static_cast<std::uint8_t>( next );
  }

  [[nodiscard]] constexpr bool operator>>( std::uint8_t& next ) noexcept
  {
    if ( empty() )
    {
      return false;
    }
    next = pop();
    return true;
  }
};

template <typename Type>
std::ostream& operator<<( std::ostream& os, const BitSet<Type>& bits )
{
  return os << static_cast<Type>( bits );
}

#endif // CUBEX_CORE_BITSET_H
