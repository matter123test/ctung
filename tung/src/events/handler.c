#include "tung/events/handler.h"
#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <stdlib.h>
#include "log.h"
#include "tung/events/event.h"
#include "tung/events/list.h"
#include "tung/renderer.h"
#include "tung/window.h"

tung_EventHandler* tung_EventHandlerCreate(tung_Window* window) {
    tung_EventHandler* handle = malloc(sizeof(tung_EventHandler));

    handle->events = tung_EventListCreate();

    glfwSetWindowUserPointer(window->handle, window);
    glfwSetFramebufferSizeCallback(window->handle, tung_Callback_FramebufferSize);
    glfwSetCursorPosCallback(window->handle, tung_Callback_CursorPos);
    glfwSetKeyCallback(window->handle, tung_Callback_Key);

    LOG_INFO("created event handler");

    return handle;
}

void tung_EventHandlerDestroy(tung_EventHandler* handle) {
    if (!handle) return;

    tung_EventListDestroy(&handle->events);
    free(handle);

    LOG_INFO("destroyed event handler");
}

void tung_Callback_WindowClose(GLFWwindow* handle) {
    if (!handle) return;

    LOG_EVENT_INFO("window closed");
}

void tung_Callback_Key(GLFWwindow* handle, int key, int scancode, int action, int mods) {
    if (!handle) return;

    if (action == GLFW_PRESS) LOG_EVENT_INFO("key down: %c", key);
    if (action == GLFW_RELEASE) LOG_EVENT_INFO("key released: %c", key);
}

void tung_Callback_WindowPos(GLFWwindow* handle, int xpos, int ypos) {
    if (!handle) return;

    LOG_EVENT_INFO("window moved x: %i y: %i", xpos, ypos);
}

void tung_Callback_FramebufferSize(GLFWwindow* handle, int width, int height) {
    if (!handle) return;

    LOG_EVENT_INFO("window resized w: %i h: %i", width, height);

    tung_Window* window = glfwGetWindowUserPointer(handle);
    if (!window) return;

    tung_RendererResizeViewport(window->renderer, width, height);
}

void tung_Callback_CursorPos(GLFWwindow* handle, double xpos, double ypos) {
    if (!handle) return;

    // LOG_EVENT_INFO("mouse pos x: %f y: %f", xpos, ypos);

    tung_Window* window = glfwGetWindowUserPointer(handle);
    if (!window) return;

    tung_Event event = {
        .type = TUNG_EVENT_MOUSE_POS,
        .mousePos = (tung_EventMousePos){
            .x = xpos,
            .y = ypos
        }
    };

    tung_EventListPush(&window->eventHandler->events, &event);
}
