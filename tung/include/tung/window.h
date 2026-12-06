#ifndef TUNG_WINDOW_H
#define TUNG_WINDOW_H

#include "tung/defines.h"

typedef struct tung_Window tung_Window;

tung_Window* tung_WindowCreate(const i8* title, u32 width, u32 height);
void         tung_WindowDestroy(tung_Window* window);

bool tung_WindowIsOpen(tung_Window* window);
void tung_WindowPollEvents(tung_Window* window);
void tung_WindowSwapBuffers(tung_Window* window);

typedef struct tung_Renderer tung_Renderer;
tung_Renderer* tung_WindowGetRenderer(tung_Window* window);

#endif  // !TUNG_WINDOW_H
