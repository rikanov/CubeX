#include "camera.h"
#include <algorithm>
#include <cmath>
Camera::Camera( std::size_t size ) : N( size ), m_dis( float( size ) * 2.8f )
{
}
void Camera::orbit( double dx, double dy )
{
  m_yaw = std::remainder( m_yaw - float( dx ) * .008f, 6.2831853f );
  m_pit = std::clamp( m_pit - float( dy ) * .008f, -1.55f, 1.55f );
}
void Camera::zoom( double delta )
{
  m_dis = std::clamp( m_dis * std::exp( -float( delta ) * .12f ), float( N ) * 2.2f, float( N ) * 15.f );
}
Matrix Camera::matrix( float aspect ) const
{
  Vector eye{ m_dis * std::cos( m_pit ) * std::sin( m_yaw ), m_dis * std::sin( m_pit ),
              -m_dis * std::cos( m_pit ) * std::cos( m_yaw ) };
  Vector f = unit( { -eye[0], -eye[1], -eye[2] } );
  Vector s = unit( cross( f, { 0, -1, 0 } ) );
  Vector u = cross( s, f );
  Matrix v{ s[0], u[0], -f[0], 0, s[1],           u[1],           -f[1],         0,
            s[2], u[2], -f[2], 0, -dot( s, eye ), -dot( u, eye ), dot( f, eye ), 1 };
  float t = 1 / std::tan( 0.3926990817f ), near = 0.05f, far = float( N ) * 30;
  Matrix p{
      t / aspect, 0, 0, 0, 0, t, 0, 0, 0, 0, ( far + near ) / ( near - far ), -1, 0, 0, 2 * far * near / ( near - far ),
      0 };
  return multiply( p, v );
}
Vector Camera::eyePosition() const
{
  return { m_dis * std::cos( m_pit ) * std::sin( m_yaw ), m_dis * std::sin( m_pit ),
           -m_dis * std::cos( m_pit ) * std::cos( m_yaw ) };
}
std::array<float, 2> Camera::project( Vector p, int w, int h, float aspect ) const
{
  auto m = matrix( aspect );
  float q[4]{};
  for ( int i = 0; i < 4; ++i )
    q[i] = m[i] * p[0] + m[4 + i] * p[1] + m[8 + i] * p[2] + m[12 + i];
  if ( q[3] <= 0 )
    return { -10000, -10000 };
  return { ( q[0] / q[3] + 1 ) * w / 2, ( 1 - q[1] / q[3] ) * h / 2 };
}
