#ifndef TUNG_EBO_H
#define TUNG_EBO_H

#include <glad/glad.h>

typedef struct tung_ElementBuffer {
    GLuint     id;
    GLsizeiptr size;
    GLuint*    data;
} tung_ElementBuffer;

tung_ElementBuffer tung_ElementBufferCreate(GLsizeiptr count, GLuint* data, GLenum usage);
void               tung_ElementBufferDestroy(tung_ElementBuffer* ebo);

void tung_ElementBufferBind(tung_ElementBuffer* ebo);
void tung_ElementBufferUnbind();

#endif  // !TUNG_EBO_H
