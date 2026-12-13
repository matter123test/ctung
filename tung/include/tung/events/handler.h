#ifndef TUNG_EVENT_HANDLER_H
#define TUNG_EVENT_HANDLER_H

#include "tung/events/keyboard.h"
#include "tung/events/list.h"
#include "tung/window.h"

typedef struct GLFWwindow GLFWwindow;

typedef struct tung_EventHandler {
    tung_EventList events;
    bool           keysFrameA[TUNG_KEY_COUNT];
    bool           keysFrameB[TUNG_KEY_COUNT];
    bool*          currentKeysFrame;
} tung_EventHandler;

tung_EventHandler* tung_EventHandlerCreate(tung_Window* window);
void               tung_EventHandlerDestroy(tung_EventHandler* handle);

// TODO: implement abstraction layer for glfw calls like window events
// tung_SetWindowResizeCallback() -> glfwSetWindowResizeCallback()
// tung_SetWindowPosCallback() -> glfwSetWindowPosCallback()

void tung_EventHandlerSetKeyPressed(tung_EventHandler* handle, tung_Key key);
void tung_EventHandlerSetKeyReleased(tung_EventHandler* handle, tung_Key key);
void tung_EventHandlerSwapKeyFrames(tung_EventHandler* handle);

// Callbacks
void tung_Callback_WindowClose(GLFWwindow* handle);
void tung_Callback_Key(GLFWwindow* handle, int key, int scancode, int action, int mods);
void tung_Callback_WindowPos(GLFWwindow* handle, int xpos, int ypos);
void tung_Callback_FramebufferSize(GLFWwindow* handle, int width, int height);
void tung_Callback_CursorPos(GLFWwindow* handle, double xpos, double ypos);

#endif  // !TUNG_EVENT_HANDLER_H
