#include "tung/events/keyboard.h"
#include <GLFW/glfw3.h>

#define TUNG_DEFINE_KEY(name) \
    case GLFW_KEY_##name:     \
        return TUNG_KEY_##name

tung_Key tung_GLFWKeyToKey(int glfwKey) {
    switch (glfwKey) {
        TUNG_DEFINE_KEY(ESCAPE);
        TUNG_DEFINE_KEY(Q);
        TUNG_DEFINE_KEY(W);
        TUNG_DEFINE_KEY(E);
        TUNG_DEFINE_KEY(R);
        TUNG_DEFINE_KEY(T);
        TUNG_DEFINE_KEY(Y);
        TUNG_DEFINE_KEY(SPACE);

        default:
            return TUNG_KEY_NONE;
    }
}
