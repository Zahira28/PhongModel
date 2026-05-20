#pragma once
// Minimal shim for "glad/glad.h" to satisfy IntelliSense when glad isn't installed.
// This does not implement an OpenGL loader. For full functionality install glad
// properly and link the generated glad.c into your project.

#ifdef _WIN32
#include <Windows.h>
#endif

#include <GL/gl.h>
#include <stddef.h>

#ifndef APIENTRY
#define APIENTRY __stdcall
#endif

// If your project uses GL_ARB or newer core functions, install glad instead of
// relying on this shim.

#ifdef __cplusplus
extern "C" {
#endif

// Some platforms/headers may not provide these newer types; alias them if needed.
#ifndef GL_SIZEIPTR_TYPE
typedef ptrdiff_t GLsizeiptr;
#define GL_SIZEIPTR_TYPE
#endif

// Declare the GL functions used by the project so the compiler/IntelliSense
// recognizes them. These are only declarations; a real OpenGL loader (glad)
// provides the function pointers at runtime.
void APIENTRY glGenVertexArrays(GLsizei n, GLuint* arrays);
void APIENTRY glGenBuffers(GLsizei n, GLuint* buffers);
void APIENTRY glBindVertexArray(GLuint array);
void APIENTRY glBindBuffer(GLenum target, GLuint buffer);
void APIENTRY glBufferData(GLenum target, GLsizeiptr size, const void* data, GLenum usage);
void APIENTRY glEnableVertexAttribArray(GLuint index);
void APIENTRY glVertexAttribPointer(GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const void* pointer);
void APIENTRY glDrawElements(GLenum mode, GLsizei count, GLenum type, const void* indices);

// Provide basic enums used in the code if they're not defined by the system
// headers (values correspond to core GL enum values).
#ifndef GL_ARRAY_BUFFER
#define GL_ARRAY_BUFFER 0x8892
#endif
#ifndef GL_ELEMENT_ARRAY_BUFFER
#define GL_ELEMENT_ARRAY_BUFFER 0x8893
#endif
#ifndef GL_STATIC_DRAW
#define GL_STATIC_DRAW 0x88E4
#endif
#ifndef GL_FLOAT
#define GL_FLOAT 0x1406
#endif
#ifndef GL_FALSE
#define GL_FALSE 0
#endif
#ifndef GL_TRIANGLES
#define GL_TRIANGLES 0x0004
#endif
#ifndef GL_UNSIGNED_INT
#define GL_UNSIGNED_INT 0x1405
#endif

#ifdef __cplusplus
}
#endif
