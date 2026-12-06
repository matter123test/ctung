#ifndef TUNG_DEFINES_H
#define TUNG_DEFINES_H

typedef int            i32;
typedef unsigned       u32;
typedef short          i16;
typedef unsigned short u16;
typedef char           i8;
typedef unsigned char  u8;
typedef float          f32;
typedef double         f64;

#define true  1
#define false 0
typedef _Bool bool;

#include <stddef.h>
typedef size_t usize;

#ifdef _WIN32
#include <basetsd.h>
typedef SSIZE_T isize;
#else
#include <sys/types.h>
typedef ssize_t isize;
#endif  // !_WIN32

typedef const i8* string;

#endif  // !TUNG_DEFINES_H
