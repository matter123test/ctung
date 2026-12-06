#include "tung/graphics/mesh.h"
#include <stdlib.h>
#include "tung/graphics/buffers/vao.h"
#include "tung/graphics/buffers/vbo.h"
#include "tung/graphics/vertex.h"

tung_Mesh* tung_MeshCreate(tung_fVertex* vertices, u32 vertexCount) {
    tung_Mesh* mesh = malloc(sizeof(tung_Mesh));

    mesh->vertices = vertices;
    mesh->vertexCount = vertexCount;

    mesh->vao = tung_VertexArrayCreate();
    tung_VertexArrayBind(&mesh->vao);

    mesh->vbo = tung_VertexBufferCreate(sizeof(tung_fVertex) * vertexCount,
                                        vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(tung_fVertex),
                          (void*)0);
    glEnableVertexAttribArray(0);

    return mesh;
}

void tung_MeshDestroy(tung_Mesh* mesh) {
    // TODO: implement a darray.h
    // so i don't have to manually deallocate the vertices

    if (!mesh) return;

    tung_VertexArrayDestroy(&mesh->vao);
    tung_VertexBufferDestroy(&mesh->vbo);

    free(mesh);
}

void tung_MeshDraw(tung_Mesh* mesh) {
    if (!mesh) return;

    tung_VertexArrayBind(&mesh->vao);
    glDrawArrays(GL_TRIANGLES, 0, 3);
}
