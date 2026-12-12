#include <stdio.h>
#include <stdlib.h>
#include "mtb/file.h"
#include "mtb/list.h"
#include "mtb/test.h"

int main() {
    char* vertexShaderSource = mtb_getFileText("C:/Users/dust/Desktop/ctung/tung/resources/shaders/vertex.glsl");
    char* fragmentShaderSource = mtb_getFileText("C:/Users/dust/Desktop/ctung/tung/resources/shaders/fragment.glsl");

    if (vertexShaderSource) printf("%s\n", vertexShaderSource);
    if (fragmentShaderSource) printf("%s\n", fragmentShaderSource);

    free(vertexShaderSource);
    free(fragmentShaderSource);

    return 0;

    MTB_TEST_INIT();

    // TODO: fix spacing when printing out names
    MTB_TEST_HEADER("MTB_LIST");

    mtb_List list = mtb_List(4, int);
    MTB_TEST("size", list.capacity == 4);
    MTB_TEST("len", list.length == 0);

    int i = 0;
    mtb_ListAppend(&list, &i);
    MTB_TEST("add", list.length == 1);

    i = 1;
    mtb_ListAppend(&list, &i);
    MTB_TEST("add", list.length == 2);

    mtb_ListPop(&list);
    MTB_TEST("pop", list.length == 1);

    MTB_TEST("get", *mtb_ListGet(&list, 0, int) == 0);
    mtb_ListAppend(&list, &i);
    MTB_TEST("get", *mtb_ListGet(&list, 1, int) == 1);

    // pop test
    mtb_ListPop(&list);
    mtb_ListPop(&list);
    MTB_TEST("pop", list.length == 0);

    MTB_TEST_HEADER("OTHER");
    MTB_TEST("add", 1 + 1 == 2);
    MTB_TEST("sub", 2 - 4 == -2);
    MTB_TEST("mult", 5 * 8 == 40);

    MTB_TEST_HEADER("SIZE");
    MTB_TEST("i32", sizeof(int) == 4);
    MTB_TEST("i16", sizeof(short) == 2);
    MTB_TEST("i8", sizeof(char) == 1);

    MTB_TEST_CLOSE();
    MTB_TEST_RETURN_CODE();
}
