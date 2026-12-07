#ifndef TUNG_WINDOW_H
#define TUNG_WINDOW_H

#include "events/event.h"
#include "tung/defines.h"

typedef struct GLFWwindow        GLFWwindow;
typedef struct tung_Renderer     tung_Renderer;
typedef struct tung_EventHandler tung_EventHandler;

typedef struct tung_Window {
    bool        isOpen;
    u32         width;
    u32         height;
    const i8*   title;
    GLFWwindow* handle;

    tung_Renderer*     renderer;
    tung_EventHandler* eventHandler;
} tung_Window;

tung_Window* tung_WindowCreate(const i8* title, u32 width, u32 height);
void         tung_WindowDestroy(tung_Window* window);

bool tung_WindowIsOpen(tung_Window* window);
void tung_WindowPollEvents(tung_Window* window);
void tung_WindowSwapBuffers(tung_Window* window);

typedef struct tung_Renderer tung_Renderer;
tung_Renderer*               tung_WindowGetRenderer(tung_Window* window);

bool tung_WindowPollEvent(tung_Window* window, tung_Event* event);

#endif  // !TUNG_WINDOW_H
