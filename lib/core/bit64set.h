#ifndef CUBEX_CORE_BITSET_H
#define CUBEX_CORE_BITSET_H

#include <bit>
#include <cassert>
#include <cstddef>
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
