#ifndef TUNG_KEYBOARD_H
#define TUNG_KEYBOARD_H

typedef enum tung_Key {
    TUNG_KEY_NONE = 0,

    TUNG_KEY_ESCAPE,
    TUNG_KEY_Q,
    TUNG_KEY_W,
    TUNG_KEY_E,
    TUNG_KEY_R,
    TUNG_KEY_T,
    TUNG_KEY_Y,
    TUNG_KEY_SPACE,

    TUNG_KEY_COUNT
} tung_Key;

tung_Key tung_GLFWKeyToKey(int glfwKey);

#endif  // !TUNG_KEYBOARD_H
