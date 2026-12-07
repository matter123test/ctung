#include "tung/window.h"
#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <stdlib.h>
#include <string.h>
#include "events/handler.h"
#include "log.h"
#include "mtb/list.h"
#include "tung/defines.h"
#include "tung/events/event.h"
#include "tung/renderer.h"

// typedef struct tung_Window {
//     bool        isOpen;
//     u32         width;
//     u32         height;
//     const i8*   title;
//     GLFWwindow* handle;

//     tung_Renderer*    renderer;
//     tung_EventHandler eventHandler;
// } tung_Window;

tung_Window* tung_WindowCreate(const i8* title, u32 width, u32 height) {
    if (!glfwInit()) {
        LOG_ERR("failed to init glfw");
        return NULL;
    }
    LOG_INFO("initialized glfw");

    tung_Window* window = malloc(sizeof(tung_Window));
    memset(window, 0, sizeof(*window));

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

tung_Renderer* tung_WindowGetRenderer(tung_Window* window) {
    if (window) {
        return window->renderer;
    }

    return NULL;
}

bool tung_WindowPollEvent(tung_Window* window, tung_Event* event) {
    if (!window) return false;

    // window->eventHandler->eventsList
    mtb_List* events = &window->eventHandler->eventsList;

    if (events->length > 0) {
        i32 front = events->length - 1;
        *event = *mtb_ListGet(events, front, tung_Event);
        mtb_ListPop(events);
        return true;
    }

    return false;
}
