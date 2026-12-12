#include "mtb/file.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* mtb_getFileText(const char* path) {
    if (!path) return NULL;

    FILE* stream = fopen(path, "r");

    if (!stream) {
        printf("path: %s\nerror: %s\n", path, strerror(errno));
        return NULL;
    }

    fseek(stream, 0L, SEEK_END);
    size_t size = ftell(stream);
    rewind(stream);

    char* block = malloc(size + 1);
    if (!block) {
        printf("path: %s\nerror: %s\n", path, strerror(errno));
        return NULL;
    }

    char   c;
    size_t i = 0;
    while ((c = fgetc(stream)) != EOF) {
        block[i] = c;
        i++;
    }
    block[i] = '\0';

    return block;
}
