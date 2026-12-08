#ifndef TUNG_EVENT_HANDLER_H
#define TUNG_EVENT_HANDLER_H

typedef struct GLFWwindow GLFWwindow;

// Callbacks
void tung_Callback_WindowClose(GLFWwindow* handle);
void tung_Callback_Key(GLFWwindow* handle, int key, int scancode, int action, int mods);
void tung_Callback_WindowPos(GLFWwindow* handle, int xpos, int ypos);
void tung_Callback_FramebufferSize(GLFWwindow* handle, int width, int height);
void tung_Callback_CursorPos(GLFWwindow* handle, double xpos, double ypos);

#endif  // !TUNG_EVENT_HANDLER_H
