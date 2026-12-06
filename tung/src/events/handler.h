#ifndef TUNG_EVENT_HANDLER_H
#define TUNG_EVENT_HANDLER_H

typedef struct GLFWwindow GLFWwindow;

#include "event.h"
#include "tung/defines.h"

typedef struct tung_EventQueue {
    usize       length;
    usize       capacity;
    tung_Event* data;
} tung_EventQueue;

tung_EventQueue tung_EventQueueCreate();
void            tung_EventQueueDestroy(tung_EventQueue* queue);

void        tung_EventQueuePush(tung_EventQueue* queue, tung_Event* event);
tung_Event* tungEventQueueFront(tung_EventQueue* queue);
void        tung_EventQueuePop(tung_EventQueue* queue);

// Callbacks
void tung_Callback_WindowClose(GLFWwindow* handle);
void tung_Callback_Key(GLFWwindow* handle, int key, int scancode, int action,
                       int mods);
void tung_Callback_WindowPos(GLFWwindow* handle, int xpos, int ypos);
void tung_Callback_FramebufferSize(GLFWwindow* handle, int width, int height);

#endif  // !TUNG_EVENT_HANDLER_H
