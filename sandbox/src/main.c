#include "tung/graphics/mesh.h"
#include "tung/graphics/vertex.h"
#include "tung/renderer.h"
#include "tung/tung.h"
#include "tung/window.h"

int main() {
    tung_fVertex vertices[3] = {
        (tung_fVertex){-0.5f, -0.5f, 0.0f},
        (tung_fVertex){0.5f, -0.5f, 0.0f},
        (tung_fVertex){0.0f, 0.5f, 0.0f},
    };

    tung_test();

    tung_Window* window = tung_WindowCreate("test", 500, 500);
    tung_Mesh* mesh = tung_MeshCreate(vertices, 3);

    while (tung_WindowIsOpen(window)) {
        tung_RendererBindBasicShader(window);
        tung_MeshDraw(mesh);

        tung_WindowSwapBuffers(window);
        tung_WindowPollEvents(window);
    }

    tung_WindowDestroy(window);
    tung_MeshDestroy(mesh);

    return 0;
}
