#include <layermap.h>
#include <patch.h>
#include "../reference_orientation.h"

#include <algorithm>
#include <array>
#include <iostream>
#include <random>
#include <span>

namespace
{
using Sequence = std::array<Spin, Patch::Capacity>;
constexpr SpinSet FullSpinSet = 0x00FFFFFFu;

bool checkRotation( const Sequence& input, int count, SpinSet mask, Spin rotation )
{
  const Patch original( std::span<const Spin>( input.data(), count ) );
  Patch current = original;
  Sequence expected = input;
  int power = 0;
  for ( int step = 1; step <= 4; ++step )
  {
    for ( int i = 0; i < count; ++i )
    {
      if ( mask & ( 1u << expected[i].id() ) )
        expected[i] = Spin( reference::compose( rotation.id(), expected[i].id() ) );
    }
    power = reference::compose( rotation.id(), power );
    const Patch previous = current;
    current = previous.rotate( mask, rotation );
    const bool countPreserved = current.count() == count;
    if ( !countPreserved )
    {
      std::cerr << "Element count changed at step " << step << '\n';
      return false;
    }
    Sequence actual = input;
    current.decode( std::span<Spin>( actual.data(), count ) );
    const bool sequenceMatches = actual == expected;
    const bool compositionMatches = current == original.rotate( mask, Spin( power ) );
    const bool patchMatches = current == Patch( std::span<const Spin>( expected.data(), count ) );
    if ( !sequenceMatches )
      std::cerr << "Sequence mismatch at step " << step << '\n';
    if ( !compositionMatches )
      std::cerr << "Composition mismatch at step " << step << '\n';
    if ( !patchMatches )
      std::cerr << "Patch mismatch at step " << step << '\n';
    if ( !( sequenceMatches && compositionMatches && patchMatches ) )
      return false;
  }
  const bool periodVerified = current == original;
  const bool originalPreserved = original == Patch( std::span<const Spin>( input.data(), count ) );
  const bool identityVerified = original.rotate( mask, Spin() ) == original;
  const bool emptyMaskVerified = original.rotate( 0, rotation ) == original;
  if ( !periodVerified )
    std::cerr << "Periodicity failed\n";
  if ( !originalPreserved )
    std::cerr << "Original patch changed\n";
  if ( !identityVerified )
    std::cerr << "Identity rotation failed\n";
  if ( !emptyMaskVerified )
    std::cerr << "Empty mask rotation failed\n";
  return periodVerified && originalPreserved && identityVerified && emptyMaskVerified;
}

bool testMask( SpinSet mask, Spin rotation, std::mt19937& random, std::uint64_t& checked )
{
  std::array<int, 24> inside{}, outside{}, ids{};
  int inCount = 0, outCount = 0;
  bool passed = true;
  for ( int id = 0; id < 24; ++id )
  {
    ids[id] = id;
    if ( mask & ( 1u << id ) )
    {
      inside[inCount] = id;
      ++inCount;
    }
    else
    {
      outside[outCount] = id;
      ++outCount;
    }
  }
  for ( int count = 0; count <= Patch::Capacity; ++count )
  {
    // Cover every feasible number of affected elements, in both orders.
    for ( int affected = 0; affected <= count; ++affected )
    {
      const bool enoughAffected = affected <= inCount;
      const bool enoughUnaffected = count - affected <= outCount;
      if ( !( enoughAffected && enoughUnaffected ) )
        continue;
      Sequence input{};
      for ( int i = 0; i < affected; ++i )
        input[i] = Spin( inside[i] );
      for ( int i = affected; i < count; ++i )
        input[i] = Spin( outside[i - affected] );
      for ( int order = 0; order < 2; ++order )
      {
        if ( !checkRotation( input, count, mask, rotation ) )
          passed = false;
        ++checked;
        std::reverse( input.begin(), input.begin() + count );
      }
    }
    for ( int sample = 0; sample < 16; ++sample )
    {
      std::shuffle( ids.begin(), ids.end(), random );
      Sequence input{};
      for ( int i = 0; i < count; ++i )
        input[i] = Spin( ids[i] );
      if ( !checkRotation( input, count, mask, rotation ) )
        passed = false;
      ++checked;
    }
  }
  return passed;
}

template <size_t N>
bool testCube( std::mt19937& random, std::uint64_t& checked )
{
  const LayerMap<N> map{};
  bool passed = true;
  for ( PosID id = 0; id < N * N * N; ++id )
  {
    const COrbit<N> orbit{ CPosition<N>( id ) };
    if ( orbit.id() != id )
      continue;
    for ( int axis = 1; axis <= 3; ++axis )
    {
      const Spin rotation( Axis( axis ), Turn( 1 ) );
      for ( LayerID layer = 0; layer < N; ++layer )
      {
        const SpinSet mask = map.spinSet( orbit, Axis( axis ), layer );
        if ( !testMask( mask, rotation, random, checked ) )
        {
          std::cerr << "Patch rotation mismatch: N=" << N << ", orbit=" << id << ", axis=" << axis
                    << ", layer=" << int( layer ) << ", mask=" << mask << '\n';
          passed = false;
        }
      }
    }
  }
  return passed;
}
} // namespace

int main()
{
  std::mt19937 random( 0xC0BEu );
  std::uint64_t checked = 0;
  const bool fullMaskPassed = testMask( FullSpinSet, Spin( Axis( 1 ), Turn( 1 ) ), random, checked );
  const bool cube2Passed = testCube<2>( random, checked );
  const bool cube3Passed = testCube<3>( random, checked );
  const bool cube4Passed = testCube<4>( random, checked );
  const bool cube5Passed = testCube<5>( random, checked );
  const bool cube6Passed = testCube<6>( random, checked );
  const bool cube7Passed = testCube<7>( random, checked );
  const bool allPassed =
      fullMaskPassed && cube2Passed && cube3Passed && cube4Passed && cube5Passed && cube6Passed && cube7Passed;
  if ( !allPassed )
    return 1;
  std::cout << "Verified " << checked << " patch rotation sequences.\n";
  return 0;
}
