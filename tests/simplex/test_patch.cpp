#include "patch.h"

#include <algorithm>
#include <array>
#include <iostream>
#include <span>

namespace
{
constexpr bool testExamples()
{
  const Patch empty;
  std::array<Spin, 0> none{};
  empty.decode( none );
  const std::array<Spin, 3> input{ Spin( 23 ), Spin( 0 ), Spin( 7 ) };
  const Patch patch( input );
  std::array<Spin, 3> output{};
  patch.decode( output );
  return empty.empty() && empty.count() == 0 && empty.spinSet() == 0 && empty.permID() == 0 && empty == Patch( 0 ) &&
         empty == Patch( none ) && !patch.empty() && patch.count() == 3 &&
         patch.spinSet() == ( ( 1u << 23 ) | 1u | ( 1u << 7 ) ) && patch.permID() == 4 &&
         patch == Patch( patch.spinSet(), 4 ) && patch != Patch( patch.spinSet() ) && output == input;
}

static_assert( sizeof( Patch ) == sizeof( uint32_t ) );
static_assert( testExamples() );

// Enumerate every subset and every lexicographic permutation independently
// of the production BitSet and factorial encoding algorithms.
bool testSubset( std::array<int, Patch::Capacity> ids, int count, std::uint64_t& checked )
{
  SpinSet mask = 0;
  for ( int i = 0; i < count; ++i )
  {
    mask |= 1u << ids[i];
  }
  int rank = 0;
  do
  {
    std::array<Spin, Patch::Capacity> input{};
    std::array<Spin, Patch::Capacity> output{};
    for ( int i = 0; i < count; ++i )
    {
      input[i] = Spin( ids[i] );
    }
    const Patch encoded( std::span<const Spin>( input.data(), count ) );
    const Patch direct( mask, static_cast<PermID>( rank ) );
    direct.decode( std::span<Spin>( output.data(), count ) );
    if ( encoded != direct || encoded.spinSet() != mask || encoded.permID() != rank || encoded.count() != count ||
         encoded.empty() != ( count == 0 ) || output != input )
    {
      std::cerr << "Patch mismatch: mask=" << mask << ", rank=" << rank << '\n';
      return false;
    }
    ++rank;
    ++checked;
  } while ( std::next_permutation( ids.begin(), ids.begin() + count ) );
  return true;
}

bool testSubsets( std::array<int, Patch::Capacity>& ids, int count, int next, std::uint64_t& checked )
{
  if ( !testSubset( ids, count, checked ) )
  {
    return false;
  }
  if ( count < Patch::Capacity )
  {
    for ( int id = next; id < 24; ++id )
    {
      ids[count] = id;
      if ( !testSubsets( ids, count + 1, id + 1, checked ) )
      {
        return false;
      }
    }
  }
  return true;
}
} // namespace

int main()
{
  std::array<int, Patch::Capacity> ids{};
  std::uint64_t checked = 0;
  constexpr std::uint64_t Expected = 1 + 24 + 24 * 23 + 24 * 23 * 22 + 24 * 23 * 22 * 21 + 24 * 23 * 22 * 21 * 20;
  if ( !testSubsets( ids, 0, 0, checked ) || checked != Expected )
  {
    return 1;
  }
  std::cout << "Verified " << checked << " patches.\n";
  return 0;
}
