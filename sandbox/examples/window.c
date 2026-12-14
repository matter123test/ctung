#include "tung/window.h"
#include <tung/tung.h>
#include "tung/events/event.h"
#include "tung/events/keyboard.h"

#define WINDOW_TITLE  "window"
#define WINDOW_WIDTH  500
#define WINDOW_HEIGHT 500

int main() {
    tung_Window* window = tung_WindowCreate(WINDOW_TITLE, WINDOW_WIDTH, WINDOW_HEIGHT);

    tung_Event event;
    while (tung_WindowIsOpen(window)) {
        while (tung_WindowPollEvent(window, &event)) {
            switch (event.type) {
                case TUNG_EVENT_KEY_PRESS:
                    if (event.keyPress.key == TUNG_KEY_ESCAPE) {
                        tung_WindowClose(window);
                    }
                    break;

                default:
                    break;
            }
        }

        tung_WindowSwapBuffers(window);
        tung_WindowPollEvents(window);
    }

    tung_WindowDestroy(window);

    return 0;
}
