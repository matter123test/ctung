#ifndef TUNG_VBO_H
#define TUNG_VBO_H

#include <glad/glad.h>

typedef struct tung_VertexBuffer {
    GLuint     id;
    GLsizeiptr size;
    GLvoid*    data;
} tung_VertexBuffer;

tung_VertexBuffer tung_VertexBufferCreate(GLsizeiptr size, GLvoid* data,
                                          GLenum usage);
void              tung_VertexBufferDestroy(tung_VertexBuffer* vbo);

void tung_VertexBufferBind(tung_VertexBuffer* vbo);
void tung_VertexBufferUnbind();

#endif  // !TUNG_VBO_H
