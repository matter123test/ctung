#ifndef TUNGL_RENDERER_H
#define TUNGL_RENDERER_H

#define TUNGL_RENDERER_GL_VERSION_MAJOR 4
#define TUNGL_RENDERER_GL_VERSION_MINOR 6

#include "tung/defines.h"

typedef struct tung_Renderer {
    i32 width;
    i32 height;
} tung_Renderer;

typedef struct GLFWwindow GLFWwindow;

tung_Renderer* tung_RendererCreate(GLFWwindow* handle);
void           tung_RendererDestroy(tung_Renderer* renderer);

void tung_RendererResizeViewport(tung_Renderer* renderer, i32 width, i32 height);

#endif  // !TUNGL_RENDERER_H
