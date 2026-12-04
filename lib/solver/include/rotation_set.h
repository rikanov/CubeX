#ifndef CUBEX_SOLVER_ROTATION_SET_H
#define CUBEX_SOLVER_ROTATION_SET_H

#include <bit64set.h>
#include <cstdint>

/// Set of candidate rotation indices, with index zero reserved for acceptance.
using RotationSet = BitSet<std::uint64_t>;

#endif // CUBEX_SOLVER_ROTATION_SET_H
