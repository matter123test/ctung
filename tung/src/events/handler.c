#include "handler.h"
#include <GLFW/glfw3.h>
#include <stdlib.h>
#include "log.h"
#include "mtb/list.h"
#include "tung/events/event.h"
#include "tung/window.h"

void tung_Callback_WindowClose(GLFWwindow* handle) {
    if (!handle) return;

    LOG_EVENT_INFO("window closed");
}

void tung_Callback_Key(GLFWwindow* handle, int key, int scancode, int action,
                       int mods) {
    if (!handle) return;

    if (action == GLFW_PRESS) LOG_EVENT_INFO("%c", key);
}

void tung_Callback_WindowPos(GLFWwindow* handle, int xpos, int ypos) {
    if (!handle) return;

    // LOG_EVENT_INFO("window moved x: %i y: %i", xpos, ypos);

    tung_Window* window = glfwGetWindowUserPointer(handle);

    if (!window) return;

    // add event
    tung_Event event = {
        .type = TUNG_EVENT_WINDOW_POS,
        .windowPos = (tung_EventWindowPos){.x = xpos, .y = ypos}
    };

    mtb_ListAppend(&window->eventHandler->eventsList, &event);
}

void tung_Callback_FramebufferSize(GLFWwindow* handle, int width, int height) {
    if (!handle) return;

    // TODO: gl resize viewport here

    LOG_EVENT_INFO("window resized w: %i h: %i", width, height);

    tung_Window* window = glfwGetWindowUserPointer(handle);
    if (!window) return;

    // add event
    tung_Event event = {
        .type = TUNG_EVENT_FRAMEBUFFER_SIZE,
        .framebufferSize = (tung_EventFramebufferSize){.width = width, .height = height}
    };

    mtb_ListAppend(&window->eventHandler->eventsList, &event);
}

void tung_Callback_CursorPos(GLFWwindow* handle, double xpos, double ypos) {
    if (!handle) return;

    // LOG_EVENT_INFO("window moved x: %i y: %i", xpos, ypos);

    tung_Window* window = glfwGetWindowUserPointer(handle);

    if (!window) return;

    // add event
    tung_Event event = {
        .type = TUNG_EVENT_MOUSE_POS,
        .mousePos = (tung_EventMousePos){.x = xpos, .y = ypos}
    };

    mtb_ListAppend(&window->eventHandler->eventsList, &event);
}

tung_EventHandler* tung_EventHandlerCreate(tung_Window* window) {
    tung_EventHandler* eventHandler = malloc(sizeof(tung_EventHandler));

    eventHandler->eventsList = mtb_List(TUNG_EVENT_QUEUE_SIZE, tung_Event);

    glfwSetWindowUserPointer(window->handle, window);

    // register callbacks
    glfwSetWindowCloseCallback(window->handle, tung_Callback_WindowClose);
    glfwSetKeyCallback(window->handle, tung_Callback_Key);
    glfwSetWindowPosCallback(window->handle, tung_Callback_WindowPos);
    glfwSetFramebufferSizeCallback(window->handle, tung_Callback_FramebufferSize);
    glfwSetCursorPosCallback(window->handle, tung_Callback_CursorPos);

    return eventHandler;
}

void tung_EventHandlerDestroy(tung_EventHandler* eventHandler) {
    if (!eventHandler) return;

    mtb_ListDestroy(&eventHandler->eventsList);
    free(eventHandler);
}
