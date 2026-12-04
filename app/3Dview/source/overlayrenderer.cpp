#include "overlayrenderer.h"
#include "simplexrenderer.h"
#include "glprogram.h"
#include <algorithm>
#include <cmath>
static constexpr Matrix screenIdentity{ 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1 };
OverlayRenderer::OverlayRenderer()
{
  m_overlayProgram = makeProgram( R"(#version 330 core
layout(location=0) in vec3 p; uniform mat4 transform;
void main(){gl_Position=transform*vec4(p,1);})",
                                  R"(#version 330 core
uniform vec4 tint; out vec4 pixel; void main(){pixel=tint;})" );
  m_overlayVP = glGetUniformLocation( m_overlayProgram, "transform" );
  m_overlayColor = glGetUniformLocation( m_overlayProgram, "tint" );
  glGenVertexArrays( 1, &m_overlayVAO );
  glGenBuffers( 1, &m_overlayVBO );
  glBindVertexArray( m_overlayVAO );
  glBindBuffer( GL_ARRAY_BUFFER, m_overlayVBO );
  glEnableVertexAttribArray( 0 );
  glVertexAttribPointer( 0, 3, GL_FLOAT, GL_FALSE, 0, nullptr );
}
void OverlayRenderer::primitive( GLenum mode, const float* p, size_t n, RGBA c )
{
  glUniform4fv( m_overlayColor, 1, c.data() );
  glBufferData( GL_ARRAY_BUFFER, n * 3 * sizeof( float ), p, GL_STREAM_DRAW );
  glDrawArrays( mode, 0, static_cast<GLsizei>( n ) );
}
void OverlayRenderer::rect( float x, float y, float w, float h, RGBA c )
{
  const float a = 2 * x / m_uiW - 1, b = 1 - 2 * y / m_uiH;
  const float d = 2 * ( x + w ) / m_uiW - 1, e = 1 - 2 * ( y + h ) / m_uiH;
  const float p[] = { a, b, 0, d, b, 0, d, e, 0, a, b, 0, d, e, 0, a, e, 0 };
  primitive( GL_TRIANGLES, p, 6, c );
}
const char* OverlayRenderer::glyph( char c )
{
  switch ( c )
  {
    case 'A':
      return "0E11111F111111";
    case 'B':
      return "1E11111E11111E";
    case 'C':
      return "0F10101010100F";
    case 'D':
      return "1E11111111111E";
    case 'E':
      return "1F10101E10101F";
    case 'F':
      return "1F10101E101010";
    case 'G':
      return "0F10101711110F";
    case 'H':
      return "1111111F111111";
    case 'I':
      return "0E04040404040E";
    case 'K':
      return "11121418141211";
    case 'L':
      return "1010101010101F";
    case 'N':
      return "11191915131311";
    case 'O':
      return "0E11111111110E";
    case 'P':
      return "1E11111E101010";
    case 'R':
      return "1E11111E141211";
    case 'S':
      return "0F10100E01011E";
    case 'T':
      return "1F040404040404";
    case 'U':
      return "1111111111110E";
    case 'V':
      return "11111111110A04";
    case 'W':
      return "11111115151B11";
    default:
      return "00000000000000";
  }
}
void OverlayRenderer::text( float x, float y, const char* str, float scale )
{
  auto hex = []( char c ) { return c <= '9' ? c - '0' : c - 'A' + 10; };
  for ( ; *str; ++str, x += 6 * scale )
  {
    char c = *str;
    if ( c >= 'a' && c <= 'z' )
      c -= 32;
    const char* g = glyph( c );
    for ( int r = 0; r < 7; ++r )
    {
      int bits = 16 * hex( g[2 * r] ) + hex( g[2 * r + 1] );
      for ( int j = 0; j < 5; ++j )
        if ( bits & ( 16 >> j ) )
          rect( x + j * scale, y + r * scale, scale, scale, { .95f, .95f, .95f, 1 } );
    }
  }
}
float OverlayRenderer::netCell() const
{
  return std::max( 1.f, std::min( { 18.f, float( m_uiW - 24 ) / ( 4 * N ), float( m_uiH - 24 ) / ( 3 * N ),
                                    float( m_uiW ) * .38f / ( 4 * N ), float( m_uiH ) * .42f / ( 3 * N ) } ) );
}
bool OverlayRenderer::netHit( double x, double y ) const
{
  if ( !m_showNet )
    return false;
  float c = netCell();
  return x >= m_uiW - 18 - 4 * N * c && x <= m_uiW - 6 && y >= m_uiH - 18 - 3 * N * c && y <= m_uiH - 6;
}
bool OverlayRenderer::menuClick( double x, double y )
{
  if ( !m_menu )
    return false;
  if ( x >= m_menuX && x < m_menuX + 260 && y >= m_menuY && y < m_menuY + 60 )
  {
    if ( y < m_menuY + 30 )
      m_showDirections = !m_showDirections;
    else
      m_showNet = !m_showNet;
  }
  else
    m_menu = false;
  return true;
}
void OverlayRenderer::drawNet( const std::uint8_t* cubes )
{
  const float c = netCell(), ox = m_uiW - 12 - 4 * N * c, oy = m_uiH - 12 - 3 * N * c;
  rect( ox - 6, oy - 6, 4 * N * c + 12, 3 * N * c + 12, { .06f, .07f, .09f, .90f } );
  // Face axes, screen-right and screen-down in world coordinates.
  struct Face
  {
    int a, u, v, col, row;
  };
  constexpr Face faces[] = { { -2, -1, -3, 1, 0 }, { 1, -3, 2, 0, 1 }, { -3, -1, 2, 1, 1 },
                             { -1, 3, 2, 2, 1 },   { 3, 1, 2, 3, 1 },  { 2, -1, 3, 1, 2 } };
  // Front viewed from -Z: screen-right is -X; left face is +X.
  for ( auto f : faces )
    for ( size_t j = 0; j < N; ++j )
      for ( size_t i = 0; i < N; ++i )
      {
        size_t p[3]{};
        p[std::abs( f.a ) - 1] = f.a > 0 ? N - 1 : 0;
        p[std::abs( f.u ) - 1] = f.u > 0 ? i : N - 1 - i;
        p[std::abs( f.v ) - 1] = f.v > 0 ? j : N - 1 - j;
        auto id = cubes[p[0] + N * ( p[1] + N * p[2] )];
        auto a = id < 24 ? SimplexRenderer::axes( id ) : std::array<int, 3>{};
        auto rgb = SimplexRenderer::color( a[std::abs( f.a ) - 1] * ( f.a > 0 ? 1 : -1 ) );
        rect( ox + ( f.col * N + i ) * c, oy + ( f.row * N + j ) * c, std::max( .5f, c - 1 ), std::max( .5f, c - 1 ),
              { rgb[0], rgb[1], rgb[2], 1 } );
      }
}
void OverlayRenderer::draw( const Matrix& vp, const Camera& camera, int w, int h, float aspect, std::size_t size,
                            const std::uint8_t* cubes )
{
  m_uiW = w;
  m_uiH = h;
  N = size;
  if ( m_uiW <= 0 || m_uiH <= 0 )
    return;
  glUseProgram( m_overlayProgram );
  glBindVertexArray( m_overlayVAO );
  glBindBuffer( GL_ARRAY_BUFFER, m_overlayVBO );
  glEnable( GL_BLEND );
  glBlendFunc( GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA );
  if ( m_showDirections )
  {
    glUniformMatrix4fv( m_overlayVP, 1, GL_FALSE, vp.data() );
    glDepthMask( GL_FALSE );
    const float length = float( N ) * .5f + .65f, tip = length + .30f;
    for ( int a = 0; a < 3; ++a )
    {
      RGBA c{ .8f, .8f, .8f, .65f };
      c[a] = 1;
      float line[6]{};
      line[a] = -length;
      line[3 + a] = length;
      primitive( GL_LINES, line, 2, c );
      for ( int sign : { -1, 1 } )
      {
        float cone[16 * 9]{};
        for ( int i = 0; i < 16; ++i )
        {
          float* p = cone + 9 * i;
          p[a] = sign * tip;
          for ( int j = 0; j < 2; ++j )
          {
            float t = 6.2831853f * ( i + j ) / 16;
            float* q = p + 3 * ( j + 1 );
            q[a] = sign * length;
            q[( a + 1 ) % 3] = .13f * std::cos( t );
            q[( a + 2 ) % 3] = .13f * std::sin( t );
          }
        }
        primitive( GL_TRIANGLES, cone, 48, c );
      }
    }
    glDepthMask( GL_TRUE );
  }
  glDisable( GL_DEPTH_TEST );
  glUniformMatrix4fv( m_overlayVP, 1, GL_FALSE, screenIdentity.data() );
  if ( m_showDirections )
  {
    constexpr const char* names[] = { "Right", "Left", "Up", "Down", "Front", "Back" };
    for ( int a = 0; a < 3; ++a )
      for ( int sign : { -1, 1 } )
      {
        Vector p{};
        p[a] = sign * ( float( N ) * .5f + 1.12f );
        auto q = camera.project( p, w, h, aspect );
        text( q[0] - 18, q[1] - 7, names[2 * a + ( sign > 0 )], 1.5f );
      }
  }
  if ( m_showNet )
    drawNet( cubes );
  if ( m_menu )
  {
    rect( m_menuX, m_menuY, 260, 60, { .12f, .14f, .17f, .98f } );
    for ( int i = 0; i < 2; ++i )
    {
      float y = m_menuY + 7 + 26 * i;
      rect( m_menuX + 8, y, 16, 16, { .65f, .68f, .72f, 1 } );
      rect( m_menuX + 10, y + 2, 12, 12, { .12f, .14f, .17f, 1 } );
      if ( i ? m_showNet : m_showDirections )
        rect( m_menuX + 12, y + 4, 8, 8, { .25f, .8f, .5f, 1 } );
      text( m_menuX + 32, y + 2, i ? "Show outstretched view" : "Show directions", 1.5f );
    }
  }
  glEnable( GL_DEPTH_TEST );
  glDisable( GL_BLEND );
}
OverlayRenderer::~OverlayRenderer()
{
  glDeleteProgram( m_overlayProgram );
  glDeleteBuffers( 1, &m_overlayVBO );
  glDeleteVertexArrays( 1, &m_overlayVAO );
}
void OverlayRenderer::toggleMenu( double x, double y, int w, int h )
{
  m_menu = !m_menu;
  m_menuX = std::clamp( float( x ), 0.f, std::max( 0.f, float( w - 260 ) ) );
  m_menuY = std::clamp( float( y ), 0.f, std::max( 0.f, float( h - 60 ) ) );
}
bool OverlayRenderer::menuOpen() const noexcept
{
  return m_menu;
}
void OverlayRenderer::closeMenu() noexcept
{
  m_menu = false;
}
