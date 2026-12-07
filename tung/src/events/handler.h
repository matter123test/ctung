#ifndef TUNG_EVENT_HANDLER_H
#define TUNG_EVENT_HANDLER_H

#include "mtb/list.h"

typedef struct GLFWwindow  GLFWwindow;
typedef struct tung_Window tung_Window;

#define TUNG_EVENT_QUEUE_SIZE 256
typedef struct tung_EventHandler {
    mtb_List eventsList;
} tung_EventHandler;

tung_EventHandler* tung_EventHandlerCreate(tung_Window* window);
void               tung_EventHandlerDestroy(tung_EventHandler* eventHandler);

// Callbacks
void tung_Callback_WindowClose(GLFWwindow* handle);
void tung_Callback_Key(GLFWwindow* handle, int key, int scancode, int action,
                       int mods);
void tung_Callback_WindowPos(GLFWwindow* handle, int xpos, int ypos);
void tung_Callback_FramebufferSize(GLFWwindow* handle, int width, int height);
void tung_Callback_CursorPos(GLFWwindow* handle, double xpos, double ypos);

#endif  // !TUNG_EVENT_HANDLER_H
