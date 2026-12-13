#include "tung/window.h"
#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <stdlib.h>
#include "log.h"
#include "tung/defines.h"
#include "tung/events/handler.h"
#include "tung/events/list.h"
#include "tung/renderer.h"

tung_Window* tung_WindowCreate(const i8* title, u32 width, u32 height) {
    if (!glfwInit()) {
        LOG_ERR("failed to init glfw");
        return NULL;
    }
    LOG_INFO("initialized glfw");

    tung_Window* window = malloc(sizeof(tung_Window));
    *window = (tung_Window){0};

    // Center window
    glfwWindowHint(GLFW_POSITION_X, 1920 / 2 - 500 / 2);
    glfwWindowHint(GLFW_POSITION_Y, 1080 / 2 - 500 / 2);

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, TUNGL_RENDERER_GL_VERSION_MAJOR);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, TUNGL_RENDERER_GL_VERSION_MINOR);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window->handle = glfwCreateWindow(width, height, title, NULL, NULL);
    window->title = title;
    window->width = width;
    window->height = height;

    if (window->handle == NULL) {
        LOG_ERR("failed to create glfwWindow");
        window->isOpen = false;
        return window;
    }
    LOG_INFO("created glfw window");

    window->isOpen = true;
    window->renderer = tung_RendererCreate(window->handle);
    window->eventHandler = tung_EventHandlerCreate(window);

    return window;
}

void tung_WindowDestroy(tung_Window* window) {
    if (!window) return;

    tung_EventHandlerDestroy(window->eventHandler);
    tung_RendererDestroy(window->renderer);

    glfwDestroyWindow(window->handle);
    LOG_INFO("destroyed glfw window");
    glfwTerminate();
    LOG_INFO("terminated glfw");

    free(window);
}

bool tung_WindowIsOpen(tung_Window* window) {
    if (!window) return false;

    return window->isOpen && !glfwWindowShouldClose(window->handle);
}

void tung_WindowPollEvents(tung_Window* window) {
    // if (!window)
    glfwPollEvents();
}

void tung_WindowSwapBuffers(tung_Window* window) {
    glfwSwapBuffers(window->handle);
}

bool tung_WindowPollEvent(tung_Window* window, tung_Event* event) {
    if (!window || !event) return false;

    if (window->eventHandler->events.length > 0) {
        *event = *tung_EventListFront(&window->eventHandler->events);
        tung_EventListPopFront(&window->eventHandler->events);
        return true;
    }

    return false;
}

void tung_WindowClose(tung_Window* window) {
    if (!window) return;

    window->isOpen = false;
}

void tung_WindowMoveCenter(tung_Window* window) {
    if (!window) return;

    GLFWmonitor* mon = glfwGetPrimaryMonitor();
    int          width, height;
    glfwGetMonitorWorkarea(mon, 0, 0, &width, &height);

    int midX = width / 2 - window->width / 2;
    int midY = height / 2 - window->height / 2;

    glfwSetWindowPos(window->handle, midX, midY);
}
