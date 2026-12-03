#include "glprogram.h"
#include <stdexcept>
static GLuint shader( GLenum type, const char* src )
{
  GLuint s = glCreateShader( type );
  glShaderSource( s, 1, &src, nullptr );
  glCompileShader( s );
  GLint ok;
  glGetShaderiv( s, GL_COMPILE_STATUS, &ok );
  if ( false == ok )
  {
    char log[4096]{};
    glGetShaderInfoLog( s, sizeof( log ), nullptr, log );
    glDeleteShader( s );
    throw std::runtime_error( log );
  }
  return s;
}
GLuint makeProgram( const char* vertex, const char* fragment )
{
  GLuint v = shader( GL_VERTEX_SHADER, vertex ), f = 0;
  try
  {
    f = shader( GL_FRAGMENT_SHADER, fragment );
  }
  catch ( ... )
  {
    glDeleteShader( v );
    throw;
  }
  GLuint p = glCreateProgram();
  glAttachShader( p, v );
  glAttachShader( p, f );
  glLinkProgram( p );
  glDeleteShader( v );
  glDeleteShader( f );
  GLint ok = 0;
  glGetProgramiv( p, GL_LINK_STATUS, &ok );
  if ( !ok )
  {
    char log[4096]{};
    glGetProgramInfoLog( p, sizeof( log ), nullptr, log );
    glDeleteProgram( p );
    throw std::runtime_error( log );
  }
  return p;
}
