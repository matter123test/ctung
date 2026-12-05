#include "tung/window.h"
#include "log.h"
#include "renderer.h"
#include "tung/defines.h"
#include <GLFW/glfw3.h>
#include <stdlib.h>
#include <string.h>

typedef struct tung_Window {
    bool        isOpen;
    u32         width;
    u32         height;
    const i8   *title;
    GLFWwindow *handle;
} tung_Window;

tung_Window *tung_WindowCreate(const i8 *title, u32 width, u32 height) {
    if (!glfwInit()) {
        LOG_ERR("failed to init glfw");
        return NULL;
    }

    tung_Window *window = malloc(sizeof(tung_Window));
    memset(window, 0, sizeof(*window));

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, TUNGL_RENDERER_GL_VERSION_MAJOR);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, TUNGL_RENDERER_GL_VERSION_MINOR);

    window->handle = glfwCreateWindow(width, height, title, NULL, NULL);
    window->title = title;
    window->width = width;
    window->height = height;

    glfwMakeContextCurrent(window->handle);

    if (window->handle == NULL) {
        LOG_ERR("failed to create glfwWindow");
        window->isOpen = false;
    } else {
        window->isOpen = true;
    }

    return window;
}

void tung_WindowDestroy(tung_Window *window) {
    if (!window)
        return;

    glfwDestroyWindow(window->handle);
    glfwTerminate();

    free(window);
}

bool tung_WindowIsOpen(tung_Window *window) {
    if (!window)
        return false;

    return window->isOpen && !glfwWindowShouldClose(window->handle);
}

void tung_WindowPollEvents(tung_Window *window) {
    // if (!window)
    glfwPollEvents();
}

void tung_WindowSwapBuffers(tung_Window *window) { glfwSwapBuffers(window->handle); }
