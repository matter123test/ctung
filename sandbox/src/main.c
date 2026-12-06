#include "tung/graphics/buffers/vao.h"
#include "tung/graphics/buffers/vbo.h"
#include "tung/graphics/shader.h"
#include "tung/window.h"

typedef struct vertex {
    f32 x, y, z;
    u8  r, g, b;
} vertex;

int main() {
    tung_Window* window = tung_WindowCreate("test", 500, 500);

    // tung_Vertex vertices[3] = {
    //     (tung_Vertex){-0.5f, -0.5f, 0.0f},
    //     (tung_Vertex){0.5f, -0.5f, 0.0f},
    //     (tung_Vertex){0.0f, 0.5f, 0.0f},
    // };

    vertex vertices[3] = {
        (vertex){-0.5f, -0.5f, 0.0f, 1.0, 0.0, 0.0},
        (vertex){0.5f, -0.5f, 0.0f, 0.0, 1.0, 0.0},
        (vertex){0.0f, 0.5f, 0.0f, 0.0, 0.0, 1.0},
    };

    tung_VertexArray  vao = tung_VertexArrayCreate();
    tung_VertexBuffer vbo = tung_VertexBufferCreate(sizeof(vertices), vertices, GL_STATIC_DRAW);

    tung_VertexBufferAddAttribute(&vbo, 0, 3, GL_FLOAT, false, sizeof(vertex));
    tung_VertexBufferAddAttribute(&vbo, 1, 3, GL_UNSIGNED_BYTE, false, sizeof(vertex));

    tung_Shader shader = tung_ShaderCreate(tung_ShaderBasicColoredVertex, tung_ShaderBasicColoredFragment);

    while (tung_WindowIsOpen(window)) {
        // update

        // draw
        tung_ShaderUse(&shader);
        tung_VertexArrayBind(&vao);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        tung_WindowSwapBuffers(window);
        tung_WindowPollEvents(window);
    }

    tung_ShaderDestroy(&shader);

    tung_VertexArrayDestroy(&vao);
    tung_VertexBufferDestroy(&vbo);

    tung_WindowDestroy(window);

    return 0;
}
