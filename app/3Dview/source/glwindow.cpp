#include "glwindow.h"
#include <GLFW/glfw3.h>
#include <stdexcept>
GLWindow::GLWindow( int width, int height, const char* title )
{
  if ( !glfwInit() )
    throw std::runtime_error( "GLFW initialization failed" );
  glfwWindowHint( GLFW_CONTEXT_VERSION_MAJOR, 3 );
  glfwWindowHint( GLFW_CONTEXT_VERSION_MINOR, 3 );
  glfwWindowHint( GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE );
  m_window = glfwCreateWindow( width, height, title, nullptr, nullptr );
  if ( !m_window )
  {
    glfwTerminate();
    throw std::runtime_error( "Window creation failed" );
  }
  makeCurrent();
  glfwSwapInterval( 1 );
}
GLWindow::~GLWindow()
{
  glfwDestroyWindow( m_window );
  glfwTerminate();
}
GLFWwindow* GLWindow::handle() const noexcept
{
  return m_window;
}
void GLWindow::makeCurrent() const noexcept
{
  glfwMakeContextCurrent( m_window );
}
void GLWindow::swapBuffers() const noexcept
{
  glfwSwapBuffers( m_window );
}
bool GLWindow::shouldClose() const noexcept
{
  return glfwWindowShouldClose( m_window );
}
