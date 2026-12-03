#pragma once
#include "geometry.h"
#include "camera.h"
#include <cstdint>
class OverlayRenderer
{
public:
  OverlayRenderer();
  ~OverlayRenderer();
  OverlayRenderer( const OverlayRenderer& ) = delete;
  OverlayRenderer& operator=( const OverlayRenderer& ) = delete;
  void draw( const Matrix& vp, const Camera& camera, int w, int h, float aspect, std::size_t size,
             const std::uint8_t* cubes );
  void toggleMenu( double x, double y, int w, int h );
  bool menuClick( double x, double y );
  bool netHit( double x, double y ) const;
  bool menuOpen() const noexcept;
  void closeMenu() noexcept;

private:
  using RGBA = std::array<float, 4>;
  bool m_showDirections = false, m_showNet = false, m_menu = false;
  float m_menuX = 0, m_menuY = 0;
  unsigned m_overlayProgram = 0, m_overlayVAO = 0, m_overlayVBO = 0;
  int m_overlayVP = -1, m_overlayColor = -1, m_uiW = 1, m_uiH = 1;
  std::size_t N = 3;
  void primitive( unsigned mode, const float* p, std::size_t n, RGBA c );
  void rect( float x, float y, float w, float h, RGBA c );
  static const char* glyph( char c );
  void text( float x, float y, const char* str, float scale = 2 );
  float netCell() const;
  void drawNet( const std::uint8_t* cubes );
};
