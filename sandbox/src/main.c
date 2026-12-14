#include <stdio.h>
#include <stdlib.h>
#include "mtb/file.h"
#include "tung/events/event.h"
#include "tung/events/keyboard.h"
#include "tung/graphics/buffers/ebo.h"
#include "tung/graphics/buffers/vao.h"
#include "tung/graphics/buffers/vbo.h"
#include "tung/graphics/shader.h"
#include "tung/window.h"

typedef struct vertex {
    f32 x, y, z;  // 12 bytes
    f32 ux, uy;   // 12 bytes
} vertex;

int main() {
    tung_Window* window = tung_WindowCreate("quad", 500, 500);

    // triangle vertices
    // vertex vertices[3] = {
    //     (vertex){-0.5f, -0.5f, 0.0f, 1.0, 0.0, 0.0},
    //     (vertex){0.5f, -0.5f, 0.0f, 0.0, 1.0, 0.0},
    //     (vertex){0.0f, 0.5f, 0.0f, 0.0, 0.0, 1.0},
    // };

    // quad vertices
    vertex vertices[4] = {
        (vertex){0.5f, 0.5f, 0.0f, 1.0, 0.0, 0.0, 1.0, 1.0},    // top right
        (vertex){0.5f, -0.5f, 0.0f, 0.0, 1.0, 0.0, 1.0, 0.0},   // bottom right
        (vertex){-0.5f, -0.5f, 0.0f, 0.0, 0.0, 1.0, 0.0, 0.0},  // bottom left
        (vertex){-0.5f, 0.5f, 0.0f, 1.0, 1.0, 0.0, 0.0, 1.0}    // top left
    };

    u32 indices[6] = {
        0, 1, 3,  // first triangle
        1, 2, 3   // second triangle
    };

    tung_VertexArray   vao = tung_VertexArrayCreate();
    tung_VertexBuffer  vbo = tung_VertexBufferCreate(sizeof(vertices), vertices, GL_STATIC_DRAW);
    tung_ElementBuffer ebo = tung_ElementBufferCreate(6, indices, GL_STATIC_DRAW);

    tung_VertexBufferAddAttribute(&vbo, 0, 3, GL_FLOAT, false, sizeof(vertex));
    tung_VertexBufferAddAttribute(&vbo, 1, 2, GL_FLOAT, false, sizeof(vertex));

    tung_VertexArrayUnbind();
    tung_VertexBufferUnbind();
    tung_ElementBufferUnbind();

    char* vertexShaderSource = mtb_getFileText("tung/resources/shaders/basic/vuv.glsl");
    char* fragmentShaderSource = mtb_getFileText("tung/resources/shaders/basic/fuv.glsl");

    tung_Shader shader = tung_ShaderCreate(vertexShaderSource, fragmentShaderSource);

    if (vertexShaderSource) free(vertexShaderSource);
    if (fragmentShaderSource) free(fragmentShaderSource);

    tung_Event event;
    while (tung_WindowIsOpen(window)) {
        // event handling
        while (tung_WindowPollEvent(window, &event)) {
            switch (event.type) {
                case TUNG_EVENT_MOUSE_POS:
                    // printf("x: %f y: %f\n", event.mousePos.x, event.mousePos.x);
                    break;

                case TUNG_EVENT_KEY_PRESS:
                    printf("press code: %i\n", event.keyPress.key);
                    if (event.keyPress.key == TUNG_KEY_ESCAPE)
                        tung_WindowClose(window);
                    break;

                case TUNG_EVENT_KEY_RELEASE:
                    printf("release code: %i\n", event.keyRelease.key);
                    break;

                default:
                    break;
            }
        }

        // update

        // draw
        tung_ShaderUse(&shader);
        tung_VertexArrayBind(&vao);
        // glDrawArrays(GL_TRIANGLES, 0, 3);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        tung_WindowSwapBuffers(window);
        tung_WindowPollEvents(window);
    }

    tung_VertexArrayDestroy(&vao);
    tung_VertexBufferDestroy(&vbo);
    tung_ElementBufferDestroy(&ebo);

    tung_ShaderDestroy(&shader);

    tung_WindowDestroy(window);

    return 0;
}
