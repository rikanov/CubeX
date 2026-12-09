#include <clayers.h>
#include "../core/reference_orientation.h"

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <type_traits>
#include <utility>

namespace
{

using CubeSizes = std::integer_sequence<size_t, 2, 3, 4, 5, 6, 7>;

template <size_t N>
constexpr uint32_t AxisMask = ( 1u << N ) - 1;

template <size_t N>
constexpr uint32_t FullMask = ( 1u << ( 3 * N ) ) - 1;

// Independent reference transformation.

template <size_t N>
constexpr uint32_t referenceRotate( uint32_t mask, int spin )
{
  uint32_t result = 0;

  for ( int axis = 1; axis <= 3; ++axis )
  {
    const int target = reference::image( spin, axis );

    for ( size_t i = 0; i < N; ++i )
    {
      const size_t sourceBit = N * ( axis - 1 ) + i;

      if ( mask & ( 1u << sourceBit ) )
      {
        const size_t targetAxis = target < 0 ? -target : target;
        const size_t targetIndex = target < 0 ? N - 1 - i : i;
        const size_t targetBit = N * ( targetAxis - 1 ) + targetIndex;

        result |= 1u << targetBit;
      }
    }
  }

  return result;
}

// Representative multi-axis layer sets.

template <size_t N>
constexpr auto sampleMasks()
{
  return std::array<uint32_t, 8>{ 0,
                                  FullMask<N>,
                                  AxisMask<N>,
                                  AxisMask<N> << N,
                                  AxisMask<N> << ( 2 * N ),
                                  FullMask<N> & 0x55555555u,
                                  FullMask<N> & 0xAAAAAAAAu,
                                  1u | ( 1u << N ) | ( 1u << ( 3 * N - 1 ) ) };
}

// Construction and representation.

template <size_t N>
constexpr bool testConstructors()
{
  bool result = Layers<N>().isEmpty() && Layers<N>().mask() == 0;

  for ( auto mask : sampleMasks<N>() )
  {
    const Layers<N> layers( mask );

    result = result && layers.mask() == mask && layers.isEmpty() == ( mask == 0 );
  }

  for ( int axis = 1; axis <= 3 && result; ++axis )
    for ( uint32_t mask = 0; mask <= AxisMask<N> && result; ++mask )
    {
      uint32_t reversed = 0;

      for ( size_t i = 0; i < N; ++i )
        if ( mask & ( 1u << i ) )
          reversed |= 1u << ( N - 1 - i );

      const Layers<N> positive( Axis( axis ), mask );
      const Layers<N> negative( Axis( -axis ), mask );

      const size_t shift = N * ( axis - 1 );

      result = positive.mask() == ( mask << shift ) && negative.mask() == ( reversed << shift );
    }

  return result;
}

// Basic set operations and algebraic properties.

template <size_t N>
constexpr bool testSetOperations()
{
  bool result = true;

  const Layers<N> empty;

  for ( auto am : sampleMasks<N>() )
  {
    const Layers<N> a( am );

    result = result && ( a | empty ).mask() == am && ( a & empty ).isEmpty() && ( a | a ).mask() == am &&
             ( a & a ).mask() == am;

    for ( auto bm : sampleMasks<N>() )
    {
      const Layers<N> b( bm );

      result = result && ( a | b ).mask() == ( am | bm ) && ( a & b ).mask() == ( am & bm ) &&
               ( a | b ).mask() == ( b | a ).mask() && ( a & b ).mask() == ( b & a ).mask() &&
               ( a | ( a & b ) ).mask() == am && ( a & ( a | b ) ).mask() == am;

      for ( auto cm : sampleMasks<N>() )
      {
        const Layers<N> c( cm );

        result = result && ( ( a | b ) | c ).mask() == ( a | ( b | c ) ).mask() &&
                 ( ( a & b ) & c ).mask() == ( a & ( b & c ) ).mask() &&
                 ( a & ( b | c ) ).mask() == ( ( a & b ) | ( a & c ) ).mask() &&
                 ( a | ( b & c ) ).mask() == ( ( a | b ) & ( a | c ) ).mask();
      }
    }
  }

  return result;
}

// Exhaustive singleton transformations.

template <size_t N>
constexpr bool testSingletonRotations()
{
  bool result = true;

  for ( size_t bit = 0; bit < 3 * N && result; ++bit )
    for ( int id = 0; id < 24 && result; ++id )
    {
      const uint32_t mask = 1u << bit;
      const Layers<N> layers( mask );

      result = layers.rotate( Spin( id ) ).mask() == referenceRotate<N>( mask, id );
    }

  return result;
}

// Representative multi-axis transformations.

template <size_t N>
constexpr bool testSampleRotations()
{
  bool result = true;

  for ( auto mask : sampleMasks<N>() )
    for ( int id = 0; id < 24 && result; ++id )
    {
      Layers<N> layers( mask );
      const auto rotated = layers.rotate( Spin( id ) );

      result = rotated.mask() == referenceRotate<N>( mask, id ) && layers.mask() == mask &&
               std::popcount( rotated.mask() ) == std::popcount( mask );
    }

  return result;
}

// Exhaustive single-axis transformations.

template <size_t N>
constexpr bool testSingleAxisRotations()
{
  bool result = true;

  for ( int axis = 1; axis <= 3 && result; ++axis )
    for ( uint32_t mask = 0; mask <= AxisMask<N> && result; ++mask )
      for ( int id = 0; id < 24 && result; ++id )
      {
        const uint32_t source = mask << ( N * ( axis - 1 ) );
        const Layers<N> layers( source );

        result = layers.rotate( Spin( id ) ).mask() == referenceRotate<N>( source, id );
      }

  return result;
}

// Exhaustive single-axis union and intersection preservation.

template <size_t N>
constexpr bool testSetPreservation()
{
  bool result = true;

  for ( int axis = 1; axis <= 3 && result; ++axis )
    for ( int id = 0; id < 24 && result; ++id )
      for ( uint32_t am = 0; am <= AxisMask<N> && result; ++am )
        for ( uint32_t bm = 0; bm <= AxisMask<N> && result; ++bm )
        {
          const Spin spin( id );

          const Layers<N> a( Axis( axis ), am );
          const Layers<N> b( Axis( axis ), bm );

          const auto ra = a.rotate( spin );
          const auto rb = b.rotate( spin );

          result = ( a | b ).rotate( spin ).mask() == ( ra | rb ).mask() &&
                   ( a & b ).rotate( spin ).mask() == ( ra & rb ).mask();
        }

  return result;
}

// Identity, inverse and composition.

template <size_t N>
constexpr bool testRotationProperties()
{
  bool result = true;

  for ( auto mask : sampleMasks<N>() )
  {
    const Layers<N> layers( mask );

    result = result && layers.rotate( Spin() ).mask() == mask;

    for ( int i = 0; i < 24 && result; ++i )
    {
      const Spin s( i );

      result = layers.rotate( s ).rotate( s.inv() ).mask() == mask;

      for ( int j = 0; j < 24 && result; ++j )
      {
        const Spin t( j );

        result = layers.rotate( s ).rotate( t ).mask() == layers.rotate( t * s ).mask();
      }
    }
  }

  return result;
}

// Compile-time verification.

template <size_t... Ns>
constexpr bool testAllConstructors( std::integer_sequence<size_t, Ns...> )
{
  return ( std::bool_constant<testConstructors<Ns>()>::value && ... );
}

template <size_t... Ns>
constexpr bool testAllSetOperations( std::integer_sequence<size_t, Ns...> )
{
  return ( std::bool_constant<testSetOperations<Ns>()>::value && ... );
}

template <size_t... Ns>
constexpr bool testAllSingletonRotations( std::integer_sequence<size_t, Ns...> )
{
  return ( std::bool_constant<testSingletonRotations<Ns>()>::value && ... );
}

template <size_t... Ns>
constexpr bool testAllSampleRotations( std::integer_sequence<size_t, Ns...> )
{
  return ( std::bool_constant<testSampleRotations<Ns>()>::value && ... );
}

template <size_t N>
constexpr bool testMultiAxisSetPreservation()
{
  bool result = true;

  for ( auto am : sampleMasks<N>() )
    for ( auto bm : sampleMasks<N>() )
      for ( int id = 0; id < 24 && result; ++id )
      {
        const Layers<N> a( am );
        const Layers<N> b( bm );
        const Spin spin( id );

        const auto ra = a.rotate( spin );
        const auto rb = b.rotate( spin );

        result = ( a | b ).rotate( spin ).mask() == ( ra | rb ).mask() &&
                 ( a & b ).rotate( spin ).mask() == ( ra & rb ).mask();
      }

  return result;
}

// Runtime verification.

template <size_t N>
bool testRuntime()
{
  const bool singleAxis = testSingleAxisRotations<N>();
  const bool preservation = testSetPreservation<N>();
  const bool properties = testRotationProperties<N>();

  if ( !singleAxis )
    std::cerr << "Layers<" << N << ">: single-axis rotation failed.\n";

  if ( !preservation )
    std::cerr << "Layers<" << N << ">: set preservation failed.\n";

  if ( !properties )
    std::cerr << "Layers<" << N << ">: rotation properties failed.\n";

  const bool multiAxis = testMultiAxisSetPreservation<N>();
  if ( !multiAxis )
    std::cerr << "Layers<" << N << ">: multi-axis set preservation failed.\n";
  return singleAxis && preservation && properties && multiAxis;
}

template <size_t... Ns>
bool testAllRuntime( std::integer_sequence<size_t, Ns...> )
{
  bool result = true;

  ( ( result = testRuntime<Ns>() && result ), ... );

  return result;
}

} // namespace

static_assert( testAllConstructors( CubeSizes{} ), "Layers constructor verification failed." );

static_assert( testAllSetOperations( CubeSizes{} ), "Layers set operation verification failed." );

static_assert( testAllSingletonRotations( CubeSizes{} ), "Layers singleton rotation verification failed." );

static_assert( testAllSampleRotations( CubeSizes{} ), "Layers sample rotation verification failed." );

int main()
{
  return testAllRuntime( CubeSizes{} ) ? 0 : 1;
}
