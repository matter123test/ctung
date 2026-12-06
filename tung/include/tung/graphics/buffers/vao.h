#ifndef TUNG_VAO_H
#define TUNG_VAO_H

#include <glad/glad.h>

typedef struct tung_VertexArray {
    GLuint id;
} tung_VertexArray;

tung_VertexArray tung_VertexArrayCreate();
void             tung_VertexArrayDestroy(tung_VertexArray* vao);

void tung_VertexArrayBind(tung_VertexArray* vao);
void tung_VertexArrayUnbind();

#endif  // !TUNG_VAO_H
