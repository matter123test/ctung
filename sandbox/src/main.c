#include "tung/graphics/mesh.h"
#include "tung/graphics/shader.h"
#include "tung/graphics/vertex.h"
#include "tung/tung.h"
#include "tung/window.h"

int main() {
    tung_fVertex vertices[3] = {
        (tung_fVertex){-0.5f, -0.5f, 0.0f},
        (tung_fVertex){0.5f, -0.5f, 0.0f},
        (tung_fVertex){0.0f, 0.5f, 0.0f},
    };

    tung_Window* window = tung_WindowCreate("test", 500, 500);
    tung_Mesh*   mesh = tung_MeshCreate(vertices, 3);

    tung_Shader shader =
        tung_ShaderCreate(tung_ShaderBasicVertex, tung_ShaderBasicFragment);

    while (tung_WindowIsOpen(window)) {
        tung_ShaderUse(&shader);
        tung_MeshDraw(mesh);

        tung_WindowSwapBuffers(window);
        tung_WindowPollEvents(window);
    }

    tung_ShaderDestroy(&shader);
    tung_MeshDestroy(mesh);

    tung_WindowDestroy(window);

    return 0;
}
