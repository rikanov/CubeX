#pragma once
#include "glwindow.h"
#include "camera.h"
#include "simplexrenderer.h"
#include "overlayrenderer.h"
#include <spin.h>
#include <span>
#include <turn.h>
#include <clayers.h>
class RubikView
{
public:
  enum class Mode
  {
    Interactive,
    Demo
  };
  explicit RubikView( std::size_t size, std::span<uint8_t> data );
  ~RubikView();
  RubikView( const RubikView& ) = delete;
  RubikView& operator=( const RubikView& ) = delete;
  std::size_t size() const noexcept;
  std::size_t index( std::size_t x, std::size_t y, std::size_t z ) const noexcept;
  void setMode( Mode mode );
  Mode mode() const noexcept;
  void setState( std::span<const uint8_t> data );
  const uint8_t* state() const noexcept;
  void rotate( Spin spin, Layer layer );
  void render();
  void run();
  bool poll();

private:
  const std::size_t N, count;
  GLWindow m_window;
  Camera m_camera;
  SimplexRenderer m_renderer;
  OverlayRenderer m_overlay;
  std::span<uint8_t> m_cubes;
  Mode m_mode = Mode::Interactive;
  Axis m_axis{};
  std::size_t m_layers = 0;
  Rotation m_rotationMatrix = identity;
  bool m_dirty = true, m_drag = false, m_mouse = false, m_locked = false, m_snap = false, m_solver = false;
  double m_lastX = 0, m_lastY = 0, m_startX = 0, m_startY = 0, m_snapStart = 0;
  Vector m_hit{};
  std::size_t m_hitId = 0;
  int m_normal = 0, m_mouseAxis = 0;
  float m_dx = 0, m_dy = 0, m_angle = 0, m_target = 0;
  bool selected( std::size_t id ) const;
  std::size_t coord( std::size_t id, int axis ) const;
  void commit( Spin spin );
  bool pick( double x, double y );
  std::array<float, 2> project( Vector p ) const;
  void mouseMove( double x, double y );
  void releaseMouse( bool cancel = false );
  void commitMouse();
  void tickMouse();
  void registerCallbacks();
  void mouseButton( int button, int action );
  void cursor( double x, double y );
  static RubikView& self( GLFWwindow* w );
};
