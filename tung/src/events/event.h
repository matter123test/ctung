#ifndef TUNG_EVENT_HANDLE
#define TUNG_EVENT_HANDLE

typedef enum tung_EventType {
    TUNG_EVENT_WINDOW_CLOSE,
    TUNG_EVENT_KEY,
    TUNG_EVENT_WINDOW_POS,
    TUNG_EVENT_FRAMEBUFFER_SIZE,
} tung_EventType;

typedef struct tung_EventWindowClose {} tung_EventWindowClose;

typedef struct tung_Event {
    tung_EventType type;
    void*          data;
} tung_Event;

#endif  // !TUNG_EVENT_HANDLE
