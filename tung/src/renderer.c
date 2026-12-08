#include "tung/renderer.h"
#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <stdlib.h>
#include <string.h>
#include "log.h"
#include "tung/graphics/shader.h"
#include "tung/window.h"

tung_Renderer* tung_RendererCreate(GLFWwindow* handle) {
    tung_Renderer* renderer = malloc(sizeof(tung_Renderer));
    memset(renderer, 1, sizeof(*renderer));

    glfwMakeContextCurrent(handle);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        LOG_ERR("failed to load GLAD");
        return NULL;
    }
    LOG_INFO("renderer created");

    // tung_RendererLoadBasicShader(renderer);

    return renderer;
}

void tung_RendererDestroy(tung_Renderer* renderer) {
    if (!renderer) return;

    // tung_ShaderDestroy(&renderer->defaultShader);
    LOG_INFO("renderer destroyed");

    free(renderer);
}

void tung_RendererResizeViewport(tung_Renderer* renderer, i32 width, i32 height) {
    if (!renderer) return;

    glViewport(0, 0, width, height);

    renderer->width = width;
    renderer->height = height;
}

void tung_RendererLoadBasicShader(tung_Renderer* renderer) {
    if (!renderer) return;

    // renderer->defaultShader =
    //     tung_ShaderCreate(tung_ShaderBasicVertex, tung_ShaderBasicFragment);

    // if (renderer->defaultShader.success) {
    //     LOG_INFO("loaded default shader");
    // }
}

void tung_RendererBindBasicShader(tung_Window* window) {
    if (!window) return;

    // tung_ShaderUse(&tung_WindowGetRenderer(window)->defaultShader);
}
