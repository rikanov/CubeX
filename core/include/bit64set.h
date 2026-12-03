#ifndef ___BIT64_SET__H
#define ___BIT64_SET__H

#include <cstdint>
#include <initializer_list>
#include <type_traits>
#include <text_output.h>

template <typename Type>
class BitSet
{
  // Csak uint16_t, uint32_t és uint64_t engedélyezett
  static_assert( std::is_same_v<Type, uint16_t> || std::is_same_v<Type, uint32_t> || std::is_same_v<Type, uint64_t>,
                 "BitSet can only be used with uint16_t, uint32_t, or uint64_t" );

  Type m_data;

public:
  constexpr BitSet() : m_data( 0 )
  {
  }
  constexpr BitSet( const Type& data ) : m_data( data )
  {
  }

  // A paraméter típusát size_t-re cseréltem, hiszen itt bit-indexeket adunk át
  constexpr BitSet( const std::initializer_list<size_t>& iList ) : m_data( 0 )
  {
    for ( auto bit : iList )
    {
      add( bit );
    }
  }
  constexpr operator Type&()
  {
    return m_data;
  }

  constexpr operator const Type&() const
  {
    return m_data;
  }

  constexpr bool contains( const size_t bit ) const
  {
    return m_data & static_cast<Type>( 1ULL << bit );
  }

  constexpr bool isLowBound( const uint8_t id ) const
  {
    return ( m_data & static_cast<Type>( ( 1ULL << id ) - 1 ) ) == 0;
  }

  constexpr bool isHighBound( const uint8_t id ) const
  {
    return m_data <= static_cast<Type>( 1ULL << id );
  }

  bool operator>>( uint8_t& next )
  {
    if ( 0 == m_data )
    {
      return false;
    }
    next = get_ctz();
    m_data &= static_cast<Type>( ~( 1ULL << next ) );
    return true;
  }

  uint8_t pop()
  {
    const uint8_t least = get_ctz();
    m_data &= static_cast<Type>( ~( 1ULL << least ) );
    return least;
  }

  constexpr void add( const size_t bit )
  {
    m_data |= static_cast<Type>( 1ULL << bit );
  }

  constexpr void remove( const size_t bit )
  {
    m_data &= static_cast<Type>( ~( 1ULL << bit ) );
  }

private:
  inline uint8_t get_ctz() const
  {
    if constexpr ( sizeof( Type ) == 8 )
    {
      return __builtin_ctzll( m_data );
    }
    else
    {
      return __builtin_ctz( m_data );
    }
  }
};

template <typename Type>
std::ostream& operator<<( std::ostream& os, const BitSet<Type>& bs )
{
  return os << static_cast<Type>( bs ) << Color::off;
}

#endif //  ! ___BIT64_SET__H
