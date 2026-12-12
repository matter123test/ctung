#ifndef TUNG_EVENT_HANDLE
#define TUNG_EVENT_HANDLE

#include "tung/defines.h"
#include "tung/events/keyboard.h"

// window events won't work because glfw doesn't
// poll immediately window events so no EVENT_WINDOW_RESIZE
typedef enum tung_EventType {
    TUNG_EVENT_NONE = 0,
    TUNG_EVENT_KEY_PRESS,
    TUNG_EVENT_KEY_RELEASE,
    TUNG_EVENT_MOUSE_POS,

    // implement
    TUNG_EVENT_MOUSE_PRESS,
    TUNG_EVENT_MOUSE_RELEASE
} tung_EventType;

typedef struct tung_EventKeyPress {
    tung_Key key;
} tung_EventKeyPress;

typedef struct tung_EventKeyRelease {
    tung_Key key;
} tung_EventKeyRelease;

typedef struct tung_EventMousePos {
    f64 x;
    f64 y;
} tung_EventMousePos;

typedef struct tung_Event {
    tung_EventType type;
    union {
        tung_EventKeyPress   keyPress;
        tung_EventKeyRelease keyRelease;
        tung_EventMousePos   mousePos;
    };
} tung_Event;

#endif  // !TUNG_EVENT_HANDLE
