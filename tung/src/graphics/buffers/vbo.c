#include "tung/graphics/buffers/vbo.h"
#include "tung/graphics/buffers/vao.h"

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

static GLsizeiptr tung_GLenumSize(GLenum type) {
    switch (type) {
        case GL_UNSIGNED_INT:
        case GL_INT:
            return 4;

        case GL_BYTE:
        case GL_UNSIGNED_BYTE:
            return 4;

        case GL_FLOAT:
            return 4;

        default:
            return 0;
    }
}
void tung_VertexBufferAddAttribute(tung_VertexBuffer* vbo, GLuint index,
                                   GLint count, GLenum type,
                                   bool normalized, GLsizei stride) {
    glVertexAttribPointer(
        index, count, type,
        normalized ? GL_TRUE : GL_FALSE,
        stride, (void*)vbo->offset);
    glEnableVertexAttribArray(index);

    vbo->offset += tung_GLenumSize(type) * count;
}
