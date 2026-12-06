#include "tung/graphics/buffers/vao.h"
#include <glad/glad.h>

tung_VertexArray tung_VertexArrayCreate() {
    tung_VertexArray vao = {0};

    glCreateVertexArrays(1, &vao.id);
    glBindVertexArray(vao.id);

    return vao;
}

void tung_VertexArrayDestroy(tung_VertexArray* vao) {
    if (!vao) return;

    glDeleteVertexArrays(1, &vao->id);
    // tung_VertexArrayUnbind();
    *vao = (tung_VertexArray){0};
}

void tung_VertexArrayBind(tung_VertexArray* vao) {
    if (!vao) return;

    glBindVertexArray(vao->id);
}

void tung_VertexArrayUnbind() { glBindVertexArray(0); }
