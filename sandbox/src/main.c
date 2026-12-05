#include "tung/tung.h"
#include "tung/window.h"

int main() {
    tung_test();

    tung_Window *window = tung_WindowCreate("test", 500, 500);

    while (tung_WindowIsOpen(window)) {
        tung_WindowSwapBuffers(window);
        tung_WindowPollEvents(window);
    }

    tung_WindowDestroy(window);

    return 0;
}
