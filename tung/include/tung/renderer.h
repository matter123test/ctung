#ifndef TUNGL_RENDERER_H
#define TUNGL_RENDERER_H

#define TUNGL_RENDERER_GL_VERSION_MAJOR 4
#define TUNGL_RENDERER_GL_VERSION_MINOR 6

typedef struct tung_Renderer tung_Renderer;
typedef struct GLFWwindow    GLFWwindow;

#include "tung/window.h"

tung_Renderer* tung_RendererCreate(GLFWwindow* handle);
void           tung_RendererDestroy(tung_Renderer* renderer);

#endif  // !TUNGL_RENDERER_H
