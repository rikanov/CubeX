#include "patch.h"

#include <algorithm>
#include <array>
#include <bitset>
#include <iostream>
#include <span>

namespace
{
constexpr std::array<std::size_t, 6> StateCounts{ 1, 24, 552, 12144, 255024, 5100480 };
static_assert( StateCounts.size() == Patch::Capacity + 1 );

constexpr bool testExamples()
{
  const Patch empty;
  std::array<Spin, 0> none{};
  empty.decode( none );
  const std::array<Spin, 3> input{ Spin( 23 ), Spin( 0 ), Spin( 7 ) };
  const Patch patch( input );
  std::array<Spin, 3> output{};
  patch.decode( output );
  const bool emptyValid = empty.empty() && empty.count() == 0 && empty.spinSet() == 0 && empty.permID() == 0 &&
                          empty.id() == 0 && empty == Patch( 0 ) && empty == Patch( none );
  const bool patchValid = !patch.empty() && patch.count() == 3 &&
                          patch.spinSet() == ( ( 1u << 23 ) | 1u | ( 1u << 7 ) ) && patch.permID() == 4 &&
                          patch == Patch( patch.spinSet(), 4 ) && patch != Patch( patch.spinSet() ) && output == input;
  bool singletonValid = true;
  for ( int id = 0; id < 24; ++id )
  {
    if ( Patch( 1u << id ).id() != static_cast<PatchID>( id ) )
      singletonValid = false;
  }
  return emptyValid && patchValid && singletonValid;
}

static_assert( sizeof( Patch ) == sizeof( uint32_t ) );
static_assert( testExamples() );

// Enumerate every subset and every lexicographic permutation independently
// of the production BitSet and factorial encoding algorithms.
template <int Count>
bool testSubset( std::array<int, Count> ids, std::bitset<StateCounts[Count]>& visited, std::uint64_t& checked )
{
  SpinSet mask = 0;
  for ( const int id : ids )
    mask |= 1u << id;

  bool passed = true;
  int rank = 0;
  do
  {
    std::array<Spin, Count> input{};
    std::array<Spin, Count> output{};
    for ( int i = 0; i < Count; ++i )
      input[i] = Spin( ids[i] );

    const Patch encoded( input );
    const Patch direct( mask, static_cast<PermID>( rank ) );
    const bool countValid = direct.count() == Count;
    const bool representationValid = encoded == direct && encoded.spinSet() == mask && encoded.permID() == rank &&
                                     encoded.count() == Count && encoded.empty() == ( Count == 0 );
    bool decodedValid = false;
    if ( countValid )
    {
      direct.decode( output );
      decodedValid = output == input;
    }
    if ( !representationValid || !decodedValid )
    {
      std::cerr << "Patch mismatch: count=" << Count << ", mask=" << mask << ", rank=" << rank << '\n';
      passed = false;
    }

    // Only evaluate id() on a verified representation.
    if ( representationValid )
    {
      const PatchID id = encoded.id();
      if ( id >= visited.size() )
      {
        std::cerr << "Patch ID out of range: count=" << Count << ", mask=" << mask << ", rank=" << rank << ", id=" << id
                  << '\n';
        passed = false;
      }
      else if ( visited.test( id ) )
      {
        std::cerr << "Duplicate Patch ID: count=" << Count << ", mask=" << mask << ", rank=" << rank << ", id=" << id
                  << '\n';
        passed = false;
      }
      else
        visited.set( id );
    }
    ++rank;
    ++checked;
  } while ( std::next_permutation( ids.begin(), ids.end() ) );
  return passed;
}

template <int Count>
bool testSubsets( std::array<int, Count>& ids, int depth, int next, std::bitset<StateCounts[Count]>& visited,
                  std::uint64_t& checked )
{
  bool passed = true;
  if ( depth == Count )
    passed = testSubset<Count>( ids, visited, checked );
  else
  {
    for ( int id = next; id <= 24 - ( Count - depth ); ++id )
    {
      ids[depth] = id;
      if ( !testSubsets<Count>( ids, depth + 1, id + 1, visited, checked ) )
        passed = false;
    }
  }
  return passed;
}

template <int Count>
bool testCount()
{
  static std::bitset<StateCounts[Count]> visited;
  visited.reset();
  std::array<int, Count> ids{};
  std::uint64_t checked = 0;
  const bool patchesValid = testSubsets<Count>( ids, 0, 0, visited, checked );
  const bool countValid = checked == StateCounts[Count];
  const bool coverageValid = visited.all();
  if ( !countValid )
    std::cerr << "Incorrect state count: count=" << Count << ", checked=" << checked << '\n';
  if ( !coverageValid )
    std::cerr << "Incomplete Patch ID coverage: count=" << Count << ", visited=" << visited.count() << '\n';

  const bool passed = patchesValid && countValid && coverageValid;
  if ( passed )
    std::cout << "Verified " << checked << " patches of size " << Count << ".\n";
  return passed;
}
} // namespace

int main()
{
  const bool emptyValid = testCount<0>();
  const bool singleValid = testCount<1>();
  const bool pairValid = testCount<2>();
  const bool tripleValid = testCount<3>();
  const bool quadrupleValid = testCount<4>();
  const bool quintupleValid = testCount<5>();
  const bool passed = emptyValid && singleValid && pairValid && tripleValid && quadrupleValid && quintupleValid;
  return passed ? 0 : 1;
}
