#ifndef TUNG_EVENT_HANDLE
#define TUNG_EVENT_HANDLE

#include "tung/defines.h"

typedef enum tung_EventType {
    TUNG_EVENT_NONE = 0,
    TUNG_EVENT_WINDOW_CLOSE,
    TUNG_EVENT_WINDOW_POS,
    TUNG_EVENT_KEY,
    TUNG_EVENT_FRAMEBUFFER_SIZE,
    TUNG_EVENT_MOUSE_POS,
} tung_EventType;

typedef struct tung_EventWindowPos {
    i32 x;
    i32 y;
} tung_EventWindowPos;

typedef struct tung_EventFramebufferSize {
    i32 width;
    i32 height;
} tung_EventFramebufferSize;

typedef struct tung_EventMousePos {
    f64 x;
    f64 y;
} tung_EventMousePos;

typedef struct tung_Event {
    tung_EventType type;
    union {
        tung_EventWindowPos       windowPos;
        tung_EventFramebufferSize framebufferSize;
        tung_EventMousePos        mousePos;
    };
} tung_Event;

#endif  // !TUNG_EVENT_HANDLE
