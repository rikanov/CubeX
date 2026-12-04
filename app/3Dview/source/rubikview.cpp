#include "rubikview.h"
#include <spin.h>
#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <numbers>
#include <cstring>
#include <GLFW/glfw3.h>

namespace
{
std::size_t checkedSize( std::size_t n, std::span<uint8_t> data )
{
  if ( n < 2 || n > 7 || data.size() != n * n * n )
    throw std::invalid_argument( "Invalid cube size or state length" );
  return n;
}
} // namespace

RubikView::RubikView( std::size_t size, std::span<uint8_t> data )
    : N( checkedSize( size, data ) ), count( N * N * N ), m_window( 900, 700, "CubeX" ), m_camera( N ), m_cubes( data )
{
  registerCallbacks();
}
RubikView::~RubikView()
{
  m_window.makeCurrent();
}
std::size_t RubikView::size() const noexcept
{
  return N;
}
std::size_t RubikView::index( std::size_t x, std::size_t y, std::size_t z ) const noexcept
{
  return x + N * ( y + N * z );
}
const uint8_t* RubikView::state() const noexcept
{
  return m_cubes.data();
}
RubikView::Mode RubikView::mode() const noexcept
{
  return m_mode;
}
void RubikView::setMode( Mode mode )
{
  if ( m_mouse || m_snap || m_solver )
    throw std::logic_error( "rotation in progress" );
  m_mode = mode;
}
void RubikView::setState( std::span<const uint8_t> data )
{
  if ( data.size() != count )
    throw std::invalid_argument( "Invalid state length" );
  if ( m_mouse || m_snap || m_solver )
    throw std::logic_error( "rotation in progress" );
  std::memmove( m_cubes.data(), data.data(), count );
  m_dirty = true;
}
std::size_t RubikView::coord( std::size_t id, int axis ) const
{
  std::size_t v = std::abs( axis ) == 1 ? id % N : std::abs( axis ) == 2 ? ( id / N ) % N : id / ( N * N );
  return axis < 0 ? N - 1 - v : v;
}
bool RubikView::selected( std::size_t id ) const
{
  return m_layers && ( m_layers & ( std::size_t{ 1 } << coord( id, m_axis ) ) );
}
void RubikView::commit( Spin spin )
{
  std::array<uint8_t, 343> next{};
  std::copy( m_cubes.begin(), m_cubes.end(), next.begin() );
  for ( std::size_t i = 0; i < count; ++i )
  {
    if ( !selected( i ) )
      continue;
    const auto dst = index( coord( i, spin.what( _X ) ), coord( i, spin.what( _Y ) ), coord( i, spin.what( _Z ) ) );
    const auto id = m_cubes[i];
    next[dst] = id < 24 ? ( Spin( id ) * spin ).id() : id;
  }
  std::copy_n( next.begin(), count, m_cubes.begin() );
}
std::array<float, 2> RubikView::project( Vector p ) const
{
  int w, h, fw, fh;
  glfwGetWindowSize( m_window.handle(), &w, &h );
  glfwGetFramebufferSize( m_window.handle(), &fw, &fh );
  if ( w <= 0 || h <= 0 || fw <= 0 || fh <= 0 )
    return {};
  return m_camera.project( p, w, h, float( fw ) / fh );
}
bool RubikView::pick( double x, double y )
{
  int w, h, fw, fh;
  glfwGetWindowSize( m_window.handle(), &w, &h );
  glfwGetFramebufferSize( m_window.handle(), &fw, &fh );
  if ( w <= 0 || h <= 0 || fw <= 0 || fh <= 0 )
    return false;
  const Vector eye = m_camera.eyePosition();
  const Vector f = unit( { -eye[0], -eye[1], -eye[2] } );
  const Vector r = unit( cross( f, { 0, -1, 0 } ) );
  const Vector u = cross( r, f );
  const float tx = float( 2 * x / w - 1 ) * float( fw ) / float( fh ) * std::tan( halfPi / 4 );
  const float ty = float( 1 - 2 * y / h ) * std::tan( halfPi / 4 );
  Vector d{};
  for ( int j = 0; j < 3; ++j )
    d[j] = f[j] + tx * r[j] + ty * u[j];
  float best = std::numeric_limits<float>::infinity();
  const float offset = float( N - 1 ) / 2;
  for ( std::size_t z = 0; z < N; ++z )
    for ( std::size_t y = 0; y < N; ++y )
      for ( std::size_t x = 0; x < N; ++x )
      {
        Vector c{ float( x ) - offset, float( y ) - offset, float( z ) - offset };
        float lo = 0, hi = best;
        int normal = 0;
        bool valid = true;
        for ( int j = 0; j < 3; ++j )
        {
          if ( std::abs( d[j] ) < 1e-7f )
          {
            if ( std::abs( eye[j] - c[j] ) > 0.48f )
              valid = false;
            continue;
          }
          float a = ( c[j] - 0.48f - eye[j] ) / d[j];
          float b = ( c[j] + 0.48f - eye[j] ) / d[j];
          int n = -( j + 1 );
          if ( a > b )
          {
            std::swap( a, b );
            n = -n;
          }
          if ( a > lo )
          {
            lo = a;
            normal = n;
          }
          hi = std::min( hi, b );
          if ( lo > hi )
          {
            valid = false;
            break;
          }
        }
        if ( valid && normal && lo < best )
        {
          best = lo;
          m_normal = normal;
          m_hitId = index( x, y, z );
          for ( int j = 0; j < 3; ++j )
            m_hit[j] = eye[j] + lo * d[j];
        }
      }
  return std::isfinite( best );
}

void RubikView::mouseMove( double x, double y )
{
  if ( !m_mouse )
    return;
  const float dx = float( x - m_startX ), dy = float( y - m_startY );
  if ( !m_locked )
  {
    if ( std::hypot( dx, dy ) < 6.f )
      return;
    float best = -1;
    const auto start = project( m_hit );
    for ( int a = 1; a <= 3; ++a )
    {
      if ( a == std::abs( m_normal ) )
        continue;
      const auto r = rotationMatrix( a, 0.01f );
      Vector p{};
      for ( int i = 0; i < 3; ++i )
        for ( int j = 0; j < 3; ++j )
          p[i] += r[3 * j + i] * m_hit[j];
      const auto end = project( p );
      const float vx = ( end[0] - start[0] ) * 100.f;
      const float vy = ( end[1] - start[1] ) * 100.f;
      const float len = std::hypot( vx, vy );
      if ( len < 1.f )
        continue;
      const float score = std::abs( dx * vx + dy * vy ) / len;
      if ( score > best )
      {
        best = score;
        m_mouseAxis = a;
        m_dx = vx;
        m_dy = vy;
      }
    }
    if ( best < 0 )
      return;
    m_locked = true;
    m_axis = Axis( m_mouseAxis );
    m_layers = std::size_t{ 1 } << coord( m_hitId, m_axis );
  }
  m_angle = std::clamp( ( dx * m_dx + dy * m_dy ) / ( m_dx * m_dx + m_dy * m_dy ), -halfPi, halfPi );
  m_rotationMatrix = rotationMatrix( m_mouseAxis, m_angle );
  m_dirty = true;
}

void RubikView::releaseMouse( bool cancel )
{
  if ( !m_mouse )
    return;
  m_mouse = false;
  if ( !m_locked )
    return;
  m_locked = false;
  m_target = ( !cancel && std::abs( m_angle ) >= halfPi / 2 ) ? std::copysign( halfPi, m_angle ) : 0.f;
  m_snapStart = glfwGetTime();
  m_snap = true;
  m_dirty = true;
}

void RubikView::commitMouse()
{
  if ( m_target != 0 )
    commit( Spin( Axis( m_mouseAxis ), Turn( m_target > 0 ? 3 : 1 ) ) );
  m_layers = 0;
  m_rotationMatrix = identity;
  m_snap = false;
  m_dirty = true;
}

void RubikView::tickMouse()
{
  if ( !m_snap )
    return;
  const float u = float( std::clamp( ( glfwGetTime() - m_snapStart ) / 0.14, 0.0, 1.0 ) );
  if ( u >= 1.f )
  {
    commitMouse();
    return;
  }
  const float e = u * u * ( 3 - 2 * u );
  m_rotationMatrix = rotationMatrix( m_mouseAxis, m_angle + ( m_target - m_angle ) * e );
  m_dirty = true;
}

void RubikView::rotate( Spin spin, Layer layer )
{
  if ( m_mouse || m_snap || m_solver )
    throw std::logic_error( "rotation in progress" );
  const std::size_t validMask = ( std::size_t{ 1 } << N ) - 1;
  if ( spin.id() >= 24 || ( layer & ~validMask ) )
    throw std::invalid_argument( "invalid layer rotation" );
  if ( spin.id() == 0 )
    return;
  const Axis axis = spin.twister();
  const unsigned q = spin.turn().id();
  if ( axis == _NA || q == 0 || q > 3 )
    throw std::invalid_argument( "invalid rotation spin" );
  if ( !layer )
    return;

  m_solver = true;
  m_axis = axis;
  m_layers = layer;
  constexpr float halfPi = std::numbers::pi_v<float> / 2;
  const float angle = ( q == 3 ? 1.f : -float( q ) ) * halfPi;
  const double duration = q == 2 ? 0.36 : 0.24;
  const double start = glfwGetTime();
  while ( !m_window.shouldClose() )
  {
    const float u = static_cast<float>( std::clamp( ( glfwGetTime() - start ) / duration, 0.0, 1.0 ) );
    if ( u >= 1.f )
      break;
    const float eased = u * u * ( 3.f - 2.f * u );
    m_rotationMatrix = rotationMatrix( axis, angle * eased );
    render();
    glfwWaitEventsTimeout( 0.008 );
  }
  // Even a closed window must not skip the logical state update.
  commit( spin );
  m_solver = false;
  m_layers = 0;
  m_rotationMatrix = identity;
  m_dirty = true;
  if ( !m_window.shouldClose() )
    render();
}

void RubikView::run()
{
  while ( 0 == m_window.shouldClose() )
  {
    tickMouse();
    if ( m_dirty )
    {
      render();
    }
    if ( 0 == m_window.shouldClose() )
    {
      if ( m_snap )
        glfwWaitEventsTimeout( 0.008 );
      else
        glfwWaitEvents();
    }
  }
}

bool RubikView::poll()
{
  glfwPollEvents();
  tickMouse();
  if ( m_window.shouldClose() )
  {
    return false;
  }
  if ( m_dirty )
  {
    render();
  }
  return true;
}
void RubikView::render()
{
  m_window.makeCurrent();
  int w, h, lw, lh;
  glfwGetFramebufferSize( m_window.handle(), &w, &h );
  glfwGetWindowSize( m_window.handle(), &lw, &lh );
  if ( w <= 0 || h <= 0 )
  {
    m_dirty = false;
    return;
  }
  glViewport( 0, 0, w, h );
  glClear( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );
  auto vp = m_camera.matrix( float( w ) / h );
  m_renderer.begin( vp );
  const float offset = float( N - 1 ) / 2;
  for ( std::size_t i = 0; i < count; ++i )
  {
    Vector center{ float( coord( i, 1 ) ) - offset, float( coord( i, 2 ) ) - offset, float( coord( i, 3 ) ) - offset };
    m_renderer.draw( m_cubes[i], center, selected( i ) ? m_rotationMatrix : identity );
  }
  m_overlay.draw( vp, m_camera, lw, lh, float( w ) / h, N, m_cubes.data() );
  m_window.swapBuffers();
  m_dirty = false;
}
RubikView& RubikView::self( GLFWwindow* w )
{
  return *static_cast<RubikView*>( glfwGetWindowUserPointer( w ) );
}
void RubikView::registerCallbacks()
{
  auto w = m_window.handle();
  glfwSetWindowUserPointer( w, this );
  glfwSetFramebufferSizeCallback( w, []( GLFWwindow* w, int, int ) { self( w ).m_dirty = true; } );
  glfwSetWindowRefreshCallback( w, []( GLFWwindow* w ) { self( w ).m_dirty = true; } );
  glfwSetMouseButtonCallback( w, []( GLFWwindow* w, int b, int a, int ) { self( w ).mouseButton( b, a ); } );
  glfwSetCursorPosCallback( w, []( GLFWwindow* w, double x, double y ) { self( w ).cursor( x, y ); } );
  glfwSetScrollCallback( w,
                         []( GLFWwindow* w, double, double y )
                         {
                           auto& a = self( w );
                           if ( !a.m_mouse && !a.m_snap && !a.m_overlay.menuOpen() )
                           {
                             a.m_camera.zoom( y );
                             a.m_dirty = true;
                           }
                         } );
  glfwSetWindowFocusCallback( w,
                              []( GLFWwindow* w, int focused )
                              {
                                if ( !focused )
                                {
                                  auto& a = self( w );
                                  a.m_drag = false;
                                  a.releaseMouse( true );
                                  a.m_overlay.closeMenu();
                                  a.m_dirty = true;
                                }
                              } );
  glfwSetKeyCallback( w,
                      []( GLFWwindow* w, int key, int, int action, int )
                      {
                        if ( key == GLFW_KEY_ESCAPE && action == GLFW_PRESS )
                        {
                          auto& a = self( w );
                          if ( a.m_overlay.menuOpen() )
                          {
                            a.m_overlay.closeMenu();
                            a.m_dirty = true;
                          }
                          else
                            glfwSetWindowShouldClose( w, GLFW_TRUE );
                        }
                      } );
}
void RubikView::mouseButton( int button, int action )
{
  auto w = m_window.handle();
  double x, y;
  glfwGetCursorPos( w, &x, &y );
  if ( button == GLFW_MOUSE_BUTTON_RIGHT && action == GLFW_PRESS && !m_mouse && !m_snap && !m_drag )
  {
    int width, height;
    glfwGetWindowSize( w, &width, &height );
    m_overlay.toggleMenu( x, y, width, height );
    m_dirty = true;
    return;
  }
  if ( button == GLFW_MOUSE_BUTTON_LEFT )
  {
    if ( action == GLFW_RELEASE )
    {
      releaseMouse();
      return;
    }
    if ( action == GLFW_PRESS )
    {
      if ( m_overlay.menuClick( x, y ) )
      {
        m_dirty = true;
        return;
      }
      if ( m_overlay.netHit( x, y ) )
        return;
      if ( m_mode == Mode::Interactive && !m_solver && !m_snap && !m_drag )
      {
        m_startX = x;
        m_startY = y;
        m_locked = false;
        m_mouse = pick( x, y );
      }
    }
  }
  if ( button == GLFW_MOUSE_BUTTON_MIDDLE )
  {
    if ( action == GLFW_RELEASE )
      m_drag = false;
    else if ( !m_mouse && !m_snap && !m_overlay.menuOpen() )
    {
      m_drag = true;
      m_lastX = x;
      m_lastY = y;
    }
  }
}
void RubikView::cursor( double x, double y )
{
  mouseMove( x, y );
  if ( m_drag )
  {
    m_camera.orbit( x - m_lastX, y - m_lastY );
    m_dirty = true;
  }
  m_lastX = x;
  m_lastY = y;
}
