#ifndef TUNG_VERTEX_H
#define TUNG_VERTEX_H

#include "tung/defines.h"

typedef struct tung_iVertex {
    i32 x;
    i32 y;
    i32 z;
} tung_iVertex;

typedef struct tung_fVertex {
    f32 x;
    f32 y;
    f32 z;
} tung_fVertex;

#endif  // !TUNG_VERTEX_H
