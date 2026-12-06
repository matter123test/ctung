#ifndef TUNG_VBO_H
#define TUNG_VBO_H

#include <glad/glad.h>
#include "tung/defines.h"

typedef struct tung_VertexBuffer {
    GLuint     id;
    GLsizeiptr size;
    GLvoid*    data;
    GLsizeiptr offset;
} tung_VertexBuffer;

tung_VertexBuffer tung_VertexBufferCreate(GLsizeiptr size, GLvoid* data, GLenum usage);
void              tung_VertexBufferDestroy(tung_VertexBuffer* vbo);

void tung_VertexBufferBind(tung_VertexBuffer* vbo);
void tung_VertexBufferUnbind();

// typedef enum tung_PrimitiveType {
//     TUNG_INT,
//     TUNG_UNSIGNED_INT,
//     TUNG_FLOAT,
//     TUNG_BYTE,
//     TUNG_UNSIGNED_BYTE,
// } tung_PrimitiveType;

// static GLsizeiptr tung_PrimitiveTypeSize(tung_PrimitiveType type);

static GLsizeiptr tung_GLenumSize(GLenum type);

void tung_VertexBufferAddAttribute(tung_VertexBuffer* vbo, GLuint index,
                                   GLint count, GLenum type,
                                   bool normalized, GLsizei stride);

#endif  // !TUNG_VBO_H
