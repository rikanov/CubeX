#pragma once
#include <array>
#include <cstddef>
using Vector = std::array<float, 3>;
using Matrix = std::array<float, 16>;
using Rotation = std::array<float, 9>;
inline constexpr Rotation identity{ 1, 0, 0, 0, 1, 0, 0, 0, 1 };
inline constexpr float halfPi = 1.5707963267948966f;
Vector cross( Vector a, Vector b );
float dot( Vector a, Vector b );
Vector unit( Vector a );
Matrix multiply( const Matrix& a, const Matrix& b );
Rotation rotationMatrix( int axis, float angle );
