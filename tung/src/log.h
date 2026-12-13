#ifndef TUNG_LOG_H
#define TUNG_LOG_H

#include <stdio.h>

#ifdef _DEBUG
#define LOG_INFO(x, ...) printf("[info]: " x "\n", ##__VA_ARGS__)
#define LOG_ERR_FUNC(x)                                                \
    printf("[error]: " x "() %s (%s:%i)\n", strerror(errno), __FILE__, \
           __LINE__);
#define LOG_ERR(x, ...) \
    printf("[error]: " x " (%s:%i)\n", ##__VA_ARGS__, __FILE__, __LINE__);

#define LOG_EVENT_INFO(x, ...) printf("[event]: " x "\n", ##__VA_ARGS__)
#else

#define LOG_INFO(x, ...) ;
#define LOG_ERR_FUNC(x)  ;
#define LOG_ERR(x, ...)  ;

#define LOG_EVENT_INFO(x, ...)

#endif  // !_DEBUG

#endif  // !TUNG_LOG_H
