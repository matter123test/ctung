#include "tung/events/handler.h"
#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <stdlib.h>
#include "log.h"
#include "tung/events/event.h"
#include "tung/events/keyboard.h"
#include "tung/events/list.h"
#include "tung/renderer.h"
#include "tung/window.h"

#define TUNG_GET_WINDOW(glfwHandle) glfwHandle != NULL ? (tung_Window*)glfwGetWindowUserPointer(glfwHandle) : NULL

tung_EventHandler* tung_EventHandlerCreate(tung_Window* window) {
    tung_EventHandler* handle = malloc(sizeof(tung_EventHandler));

    handle->events = tung_EventListCreate();

    glfwSetWindowUserPointer(window->handle, window);
    glfwSetFramebufferSizeCallback(window->handle, tung_Callback_FramebufferSize);
    glfwSetCursorPosCallback(window->handle, tung_Callback_CursorPos);
    glfwSetKeyCallback(window->handle, tung_Callback_Key);
    glfwSetWindowPosCallback(window->handle, tung_Callback_WindowPos);

    handle->currentKeysFrame = handle->keysFrameA;  // swap chain

    LOG_INFO("created event handler");

    return handle;
}

void tung_EventHandlerDestroy(tung_EventHandler* handle) {
    if (!handle) return;

    tung_EventListDestroy(&handle->events);
    free(handle);

    LOG_INFO("destroyed event handler");
}

void tung_EventHandlerSetKeyPressed(tung_EventHandler* handle, tung_Key key) {
    if (!handle) return;
    handle->currentKeysFrame[key] = true;
}

void tung_EventHandlerSetKeyReleased(tung_EventHandler* handle, tung_Key key) {
    if (!handle) return;
    handle->currentKeysFrame[key] = false;
}

void tung_EventHandlerSwapKeyFrames(tung_EventHandler* handle) {
    if (!handle) return;

    if (handle->currentKeysFrame == handle->keysFrameA)
        handle->currentKeysFrame = handle->keysFrameB;
    else
        handle->currentKeysFrame = handle->keysFrameA;
}

void tung_Callback_WindowClose(GLFWwindow* handle) {
    if (!handle) return;

    LOG_EVENT_INFO("window closed");
}

void tung_Callback_Key(GLFWwindow* handle, int key, int scancode, int action, int mods) {
    tung_Window* window = TUNG_GET_WINDOW(handle);

    tung_Key   tKey = tung_GLFWKeyToKey(key);
    tung_Event event;

    switch (action) {
        case GLFW_PRESS:
            event.type = TUNG_EVENT_KEY_PRESS;
            event.keyPress = (tung_EventKeyPress){.key = tKey};
            tung_EventHandlerSetKeyPressed(window->eventHandler, tKey);

            break;

        case GLFW_RELEASE:
            event.type = TUNG_EVENT_KEY_RELEASE;
            event.keyRelease = (tung_EventKeyRelease){.key = tKey};
            tung_EventHandlerSetKeyReleased(window->eventHandler, tKey);

            break;

        default:
            break;
    }

    tung_EventListPush(&window->eventHandler->events, &event);
}

void tung_Callback_WindowPos(GLFWwindow* handle, int xpos, int ypos) {
    if (!handle) return;

    LOG_EVENT_INFO("window moved x: %i y: %i", xpos, ypos);
}

void tung_Callback_FramebufferSize(GLFWwindow* handle, int width, int height) {
    tung_Window* window = TUNG_GET_WINDOW(handle);
    if (!window) return;
    tung_RendererResizeViewport(window->renderer, width, height);

    LOG_EVENT_INFO("window resized w: %i h: %i", width, height);
}

void tung_Callback_CursorPos(GLFWwindow* handle, double xpos, double ypos) {
    tung_Window* window = TUNG_GET_WINDOW(handle);
    if (!window) return;

    tung_Event event = {
        .type = TUNG_EVENT_MOUSE_POS,
        .mousePos = (tung_EventMousePos){
            .x = xpos,
            .y = ypos
        }
    };

    tung_EventListPush(&window->eventHandler->events, &event);

    // LOG_EVENT_INFO("mouse pos x: %f y: %f", xpos, ypos);
}
