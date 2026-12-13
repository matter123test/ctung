#ifndef TUNG_GRAPHICS_DEFINES_H
#define TUNG_GRAPHICS_DEFINES_H

#include "tung/defines.h"
#include "tung/graphics/buffers/vao.h"
#include "tung/graphics/shader.h"

void tung_GLDrawTriangles(tung_Shader* shader, tung_VertexArray* vao, usize indices);

#endif  // !TUNG_GRAPHICS_DEFINES_H
