#pragma once
#include "geometry.h"
class Camera
{
public:
  explicit Camera( std::size_t size );
  void orbit( double dx, double dy );
  void zoom( double delta );
  Matrix matrix( float aspect ) const;
  Vector eyePosition() const;
  std::array<float, 2> project( Vector p, int w, int h, float aspect ) const;

private:
  std::size_t N;
  float m_yaw = -.65f, m_pit = -.48f, m_dis;
};
