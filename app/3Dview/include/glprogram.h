#pragma once
#define GL_GLEXT_PROTOTYPES
#include <GLFW/glfw3.h>
#include <GL/glext.h>
GLuint makeProgram( const char* vertex, const char* fragment );
