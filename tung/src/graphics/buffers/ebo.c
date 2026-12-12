#include "tung/graphics/buffers/ebo.h"

tung_ElementBuffer tung_ElementBufferCreate(GLsizeiptr count, GLuint* data, GLenum usage) {
    tung_ElementBuffer ebo = {0};
    ebo.size = count * sizeof(GLuint);
    ebo.data = data;

    glCreateBuffers(1, &ebo.id);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo.id);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, ebo.size, data, usage);

    return ebo;
}

void tung_ElementBufferDestroy(tung_ElementBuffer* ebo) {
    if (!ebo) return;

    tung_ElementBufferUnbind();
    glDeleteBuffers(1, &ebo->id);
    *ebo = (tung_ElementBuffer){0};
}

void tung_ElementBufferBind(tung_ElementBuffer* ebo) {
    if (!ebo) return;

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo->id);
}

void tung_ElementBufferUnbind() {
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}
