#include "tung/events/keyboard.h"
#include <GLFW/glfw3.h>

#define DEFINE_KEY(name)  \
    case GLFW_KEY_##name: \
        return TUNG_KEY_##name

tung_Key tung_GLFWKeyToKey(int glfwKey) {
    switch (glfwKey) {
        DEFINE_KEY(Q);
        DEFINE_KEY(W);
        DEFINE_KEY(E);
        DEFINE_KEY(R);
        DEFINE_KEY(T);
        DEFINE_KEY(Y);

        default:
            return TUNG_KEY_NONE;
    }
}
