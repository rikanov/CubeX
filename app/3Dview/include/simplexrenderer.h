#pragma once
#include "geometry.h"
#include <cstdint>
class SimplexRenderer
{
public:
  SimplexRenderer();
  ~SimplexRenderer();
  SimplexRenderer( const SimplexRenderer& ) = delete;
  SimplexRenderer& operator=( const SimplexRenderer& ) = delete;
  void begin( const Matrix& vp );
  void draw( std::uint8_t id, Vector center, const Rotation& rotation );
  static Vector color( int axis );
  static std::array<int, 3> axes( unsigned id );

private:
  unsigned m_vao = 0, m_vbo = 0, m_prg = 0;
  int m_vp = -1, m_center = -1, m_colors = -1, m_rotation = -1;
};
