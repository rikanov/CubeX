#ifndef CUBEX_UI_H
#define CUBEX_UI_H
#include <cube_output.h>
#include <rubikview.h>
#include <memory>

template <cube_size N>
class CubeXUI
{
  CFrame<N> m_frame;
  std::array<uint8_t, N * N * N> m_viewArray{};
  std::unique_ptr<RubikView> m_view3D;

public:
  CubeXUI() = default;
  CubeXUI( const CubeXUI& ) = delete;
  CubeXUI& operator=( const CubeXUI& ) = delete;

  void operator<<( const Rotate<N>& slice )
  {
    m_frame << slice;
    if ( m_view3D && slice.spin().id() != 0 && slice.layer() )
      m_view3D->rotate( slice.spin(), slice.layer() );
  }
  void print() const
  {
    cli::print( m_frame );
  }
  void view3D()
  {
    if ( m_view3D )
      return;
    m_viewArray = m_frame.snapshot();
    m_view3D = std::make_unique<RubikView>( N, m_viewArray );
    m_view3D->setMode( RubikView::Mode::Demo );
  }
  void runView3D()
  {
    if ( m_view3D )
    {
      m_view3D->run();
      closeView3D();
    }
  }
  void closeView3D()
  {
    m_view3D.reset();
  }
};
#endif // CUBEX_UI_H
