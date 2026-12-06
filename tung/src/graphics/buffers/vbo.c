#include "tung/graphics/buffers/vbo.h"

tung_VertexBuffer tung_VertexBufferCreate(GLsizeiptr size, GLvoid* data,
                                          GLenum usage) {
    tung_VertexBuffer vbo = {0};
    vbo.size = size;
    vbo.data = data;

    glCreateBuffers(1, &vbo.id);
    glBindBuffer(GL_ARRAY_BUFFER, vbo.id);
    glBufferData(GL_ARRAY_BUFFER, size, data, usage);

    return vbo;
}

void tung_VertexBufferDestroy(tung_VertexBuffer* vbo) {
    if (!vbo) return;

    glDeleteBuffers(1, &vbo->id);
    // tung_VertexBufferUnbind();
    *vbo = (tung_VertexBuffer){0};
}

void tung_VertexBufferBind(tung_VertexBuffer* vbo) {
    if (!vbo) return;

    glBindBuffer(GL_ARRAY_BUFFER, vbo->id);
}
void tung_VertexBufferUnbind() { glBindBuffer(GL_ARRAY_BUFFER, 0); }
