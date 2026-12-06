#ifndef TUNG_MESH_H
#define TUNG_MESH_H

#include "buffers/vao.h"
#include "buffers/vbo.h"
#include "vertex.h"

typedef struct tung_Mesh {
    tung_fVertex*     vertices;
    u32               vertexCount;
    tung_VertexArray  vao;
    tung_VertexBuffer vbo;
} tung_Mesh;

tung_Mesh* tung_MeshCreate(tung_fVertex* vertices, u32 vertexCount);
void       tung_MeshDestroy(tung_Mesh* mesh);
void       tung_MeshDraw(tung_Mesh* mesh);

#endif  // !TUNG_MESH_H
