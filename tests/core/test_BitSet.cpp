#include <bit64set.h>
#include <iostream>
#include <sstream>
#include <random>

namespace
{
template <typename Type>
constexpr bool verifyMap( Type value )
{
  using Set = BitSet<Type>;
  const Set bits( value );
  constexpr int capacity = static_cast<int>( Set::Capacity );
  const auto identity = []( int i ) { return i; };
  const auto reverse = []( int i ) { return capacity - 1 - i; };
  const auto parity = []( int i ) { return i % 2; };
  const auto constant = []( int ) { return capacity - 1; };
  const auto check = [&]( auto func )
  {
    Type expected = 0;
    for ( int i = 0; i < capacity; ++i )
      if ( ( std::uint64_t( value ) >> i ) & 1u )
        expected |= static_cast<Type>( std::uint64_t( 1 ) << func( i ) );
    int previous = -1;
    int calls = 0;
    bool ordered = true;
    const auto mapped = bits.map(
        [&]( int i )
        {
          ordered = ordered && previous < i;
          previous = i;
          ++calls;
          return func( i );
        } );
    return ordered && calls == bits.count() && static_cast<Type>( mapped ) == expected &&
           static_cast<Type>( func * bits ) == expected && static_cast<Type>( bits ) == value;
  };
  return check( identity ) && check( reverse ) && check( parity ) && check( constant );
}

template <typename Type>
constexpr bool verify( Type value )
{
  using Set = BitSet<Type>;
  const Set bits( value );
  Set extracted( value );
  Set popped( value );
  Set rebuilt;
  int count = 0;
  int first = -1;
  int last = -1;
  for ( std::size_t i = 0; i < Set::Capacity; ++i )
  {
    const bool present = ( ( std::uint64_t( value ) >> i ) & 1u ) != 0;
    if ( bits.contains( i ) != present || bits.rank( i ) != count )
      return false;

    Set added( value );
    added.add( i );
    added.add( i );
    if ( static_cast<Type>( added ) != static_cast<Type>( std::uint64_t( value ) | ( std::uint64_t( 1 ) << i ) ) )
      return false;
    Set removed( value );
    removed.remove( i );
    removed.remove( i );
    if ( static_cast<Type>( removed ) != static_cast<Type>( std::uint64_t( value ) & ~( std::uint64_t( 1 ) << i ) ) )
      return false;

    if ( present )
    {
      if ( first == -1 )
        first = static_cast<int>( i );
      last = static_cast<int>( i );
      ++count;
      rebuilt.add( i );
      std::uint8_t next = 255;
      if ( !( extracted >> next ) || next != i || popped.pop() != i )
        return false;
    }
  }
  for ( unsigned i = 0; i <= 255; ++i )
  {
    if ( bits.isLowBound( i ) != ( first == -1 || first >= static_cast<int>( i ) ) ||
         bits.isHighBound( i ) != ( last <= static_cast<int>( i ) ) )
      return false;
  }
  std::uint8_t next = 255;
  return verifyMap( value ) && bits.count() == count && bits.empty() == ( count == 0 ) &&
         static_cast<Type>( bits ) == value && static_cast<Type>( rebuilt ) == value && extracted.empty() &&
         popped.empty() && !( extracted >> next ) && next == 255;
}

template <typename Type>
constexpr bool verifyBasics()
{
  using Set = BitSet<Type>;
  Set bits{ 0, 3, Set::Capacity - 1, 3 };
  const Type expected = static_cast<Type>( 9u | ( std::uint64_t( 1 ) << ( Set::Capacity - 1 ) ) );
  if ( static_cast<Type>( bits ) != expected || bits.count() != 3 || !verify( expected ) )
    return false;
  Type& raw = bits;
  raw = 0;
  const Set& constant = bits;
  const Type& view = constant;
  return view == 0 && bits.empty() && verify( Type( 0 ) ) && verify( std::numeric_limits<Type>::max() );
}

static_assert( verifyBasics<std::uint16_t>() );
static_assert( verifyBasics<std::uint32_t>() );
static_assert( verifyBasics<std::uint64_t>() );

template <typename Type>
bool check( Type value )
{
  if ( !verify( value ) )
  {
    std::cerr << "BitSet<" << BitSet<Type>::Capacity << "> failed for mask " << value << '\n';
    return false;
  }
  return true;
}

template <typename Type>
bool test()
{
  using Set = BitSet<Type>;
  if ( !verifyBasics<Type>() )
    return false;
  for ( std::size_t i = 0; i < Set::Capacity; ++i )
  {
    const Type single = static_cast<Type>( std::uint64_t( 1 ) << i );
    if ( !check( single ) || !check( static_cast<Type>( ~single ) ) )
      return false;
  }
  if constexpr ( Set::Capacity == 16 )
  {
    for ( std::uint32_t value = 0; value < 65536u; ++value )
      if ( !check( static_cast<Type>( value ) ) )
        return false;
  }
  else
  {
    std::mt19937_64 random( 0xC0BEu );
    for ( int i = 0; i < 4096; ++i )
      if ( !check( static_cast<Type>( random() ) ) )
        return false;
  }
  std::ostringstream actual, expected;
  const Set bits( std::numeric_limits<Type>::max() );
  actual << bits;
  expected << std::numeric_limits<Type>::max();
  return actual.str() == expected.str();
}
} // namespace

int main()
{
  const bool success = test<std::uint16_t>() && test<std::uint32_t>() && test<std::uint64_t>();
  if ( !success )
    std::cerr << "BitSet verification failed.\n";
  return success ? 0 : 1;
}
