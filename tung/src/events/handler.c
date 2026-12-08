#include "handler.h"
#include <GLFW/glfw3.h>
#include "log.h"
#include "tung/window.h"

void tung_Callback_WindowClose(GLFWwindow* handle) {
    if (!handle) return;

    LOG_EVENT_INFO("window closed");
}

void tung_Callback_Key(GLFWwindow* handle, int key, int scancode, int action, int mods) {
    if (!handle) return;

    if (action == GLFW_PRESS) {
        LOG_EVENT_INFO("key down: %c", key);
    }

    if (action == GLFW_RELEASE) {
        LOG_EVENT_INFO("key released: %c", key);
    }
}

void tung_Callback_WindowPos(GLFWwindow* handle, int xpos, int ypos) {
    if (!handle) return;

    LOG_EVENT_INFO("window moved x: %i y: %i", xpos, ypos);
}

void tung_Callback_FramebufferSize(GLFWwindow* handle, int width, int height) {
    if (!handle) return;

    LOG_EVENT_INFO("window resized w: %i h: %i", width, height);
}

void tung_Callback_CursorPos(GLFWwindow* handle, double xpos, double ypos) {
    if (!handle) return;

    LOG_EVENT_INFO("mouse pos x: %f y: %f", xpos, ypos);
}
