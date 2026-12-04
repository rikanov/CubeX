#include "simplexrenderer.h"
#include "glprogram.h"
#include <spin.h>
#include <algorithm>
SimplexRenderer::SimplexRenderer()
{
  const char* vs =
      R"(#version 330 core
            layout(location=0) in vec3 pos;
            layout(location=1) in vec2 uv;
            layout(location=2) in float face;
            uniform mat4 vp;
            uniform vec3 center;
            uniform mat3 rotation;
            flat out float lighting;
            out vec2 tex;
            flat out int side;
            void main()
            {
                tex=uv;
                side=int(face);
                vec3 n = vec3(0.0);
                n[side/2] = 1.0;
                vec3 w = rotation * n;
                lighting = dot(w*w, vec3(0.83, 1.0, 0.92));
                gl_Position = vp * vec4(rotation * (pos + center), 1.0);
            }
        )";

  const char* fs =
      R"(#version 330 core
            in vec2 tex;
            flat in int side;
            flat in float lighting;
            uniform vec3 colors[6];
            out vec4 pixel;
            void main()
            {
                float edge = min( min( tex.x, 1.0 - tex.x), min( tex.y, 1.0 - tex.y ) );
                float k = smoothstep( 0.055, 0.065, edge);
                vec3 c = colors[side];
                float light = lighting;
                pixel = vec4( mix( vec3( 0.035 ), c * light, k ), 1.0 );
            }
        )";

  m_prg = makeProgram( vs, fs );
  m_vp = glGetUniformLocation( m_prg, "vp" );
  m_center = glGetUniformLocation( m_prg, "center" );
  m_colors = glGetUniformLocation( m_prg, "colors[0]" );
  m_rotation = glGetUniformLocation( m_prg, "rotation" );

  std::array<float, 36 * 6> vertices{};
  std::size_t k = 0;
  constexpr int corners[6] = { 0, 1, 2, 0, 2, 3 };
  constexpr float uv[4][2] = { { 0, 0 }, { 1, 0 }, { 1, 1 }, { 0, 1 } };

  for ( int axis = 0; axis < 3; ++axis )
    for ( int sign = 0; sign < 2; ++sign )
      for ( int corner : corners )
      {
        Vector p{};
        p[axis] = sign ? 0.48f : -0.48f;
        p[( axis + 1 ) % 3] = ( uv[corner][0] - 0.5f ) * 0.96f;
        p[( axis + 2 ) % 3] = ( uv[corner][1] - 0.5f ) * 0.96f;
        for ( float x : p )
        {
          vertices[k++] = x;
        }
        vertices[k++] = uv[corner][0];
        vertices[k++] = uv[corner][1];
        vertices[k++] = float( 2 * axis + sign );
      }
  glGenVertexArrays( 1, &m_vao );
  glBindVertexArray( m_vao );
  glGenBuffers( 1, &m_vbo );
  glBindBuffer( GL_ARRAY_BUFFER, m_vbo );
  glBufferData( GL_ARRAY_BUFFER, sizeof( vertices ), vertices.data(), GL_STATIC_DRAW );
  for ( GLuint i = 0; i < 3; ++i )
  {
    glEnableVertexAttribArray( i );
    glVertexAttribPointer( i,
                           i == 0   ? 3
                           : i == 1 ? 2
                                    : 1,
                           GL_FLOAT, GL_FALSE, 6 * sizeof( float ),
                           reinterpret_cast<void*>( std::size_t( i == 0   ? 0
                                                                 : i == 1 ? 3
                                                                          : 5 ) *
                                                    sizeof( float ) ) );
  }
  glEnable( GL_DEPTH_TEST );
  glClearColor( 0.13f, 0.14f, 0.16f, 1 );
}
Vector SimplexRenderer::color( int a )
{
  switch ( a )
  {
    case -3:
      return { 0.65f, 0.00f, 0.04f };
    case -2:
      return { 0.04f, 0.22f, 0.9f };
    case -1:
      return { 1.00f, 0.93f, 0.00f };
    case 1:
      return { 0.95f, 0.95f, 0.95f };
    case 2:
      return { 0.03f, 0.65f, 0.22f };
    case 3:
      return { 1.f, 0.50f, 0.00f };
    default:
      return { 0.43f, 0.43f, 0.43f };
  }
}
std::array<int, 3> SimplexRenderer::axes( unsigned id )
{
  if ( id >= 24 )
    return {};
  Spin s( static_cast<uint8_t>( id ) );
  return { int( s.what( _X ) ), int( s.what( _Y ) ), int( s.what( _Z ) ) };
}
SimplexRenderer::~SimplexRenderer()
{
  glDeleteProgram( m_prg );
  glDeleteBuffers( 1, &m_vbo );
  glDeleteVertexArrays( 1, &m_vao );
}
void SimplexRenderer::begin( const Matrix& vp )
{
  glUseProgram( m_prg );
  glBindVertexArray( m_vao );
  glUniformMatrix4fv( m_vp, 1, GL_FALSE, vp.data() );
}
void SimplexRenderer::draw( std::uint8_t id, Vector center, const Rotation& rotation )
{
  std::array<float, 18> rgb{};
  auto a = axes( id );
  for ( int j = 0; j < 6; ++j )
  {
    auto col = color( a[j / 2] * ( j % 2 ? 1 : -1 ) );
    std::copy( col.begin(), col.end(), rgb.begin() + 3 * j );
  }
  glUniform3fv( m_colors, 6, rgb.data() );
  glUniform3fv( m_center, 1, center.data() );
  glUniformMatrix3fv( m_rotation, 1, GL_FALSE, rotation.data() );
  glDrawArrays( GL_TRIANGLES, 0, 36 );
}
