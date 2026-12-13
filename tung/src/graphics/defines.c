#include "tung/graphics/defines.h"

void tung_GLDrawTriangles(tung_Shader* shader, tung_VertexArray* vao, usize indices) {
    tung_ShaderUse(shader);
    tung_VertexArrayBind(vao);
    glDrawElements(GL_TRIANGLES, indices, GL_UNSIGNED_INT, 0);
}
