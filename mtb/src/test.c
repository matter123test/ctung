#include "mtb/test.h"
#include <stdio.h>
#include "mtb/list.h"

mtb_TestContext _mtb_TestContext;

#define CONTEXT           _mtb_TestContext
#define MTB_TEST_CAPACITY 8
#define OK_MSG            "\033[32mOK\033[0m"
#define FAIL_MSG          "\033[31mFAIL\033[0m"

void mtb_TestContextCreate() {
    CONTEXT = (mtb_TestContext){0};

    CONTEXT.tests = mtb_List(MTB_TEST_CAPACITY, mtb_Test);
}

void mtb_TestContextAdd(mtb_Test test) {
    if (test.type == MTB_TEST) CONTEXT.totalCount++;

    if (test.success)
        CONTEXT.successCount++;
    else
        CONTEXT.failCount++;

    mtb_ListAppend(&CONTEXT.tests, &test);
}

void mtb_TestContextDestroy() {
    mtb_ListDestroy(&CONTEXT.tests);
    CONTEXT = (mtb_TestContext){0};
}

void mtb_TestPrintResults() {
    // printf("NUM\t\tNAME\tCONDITION\t\t\n");

    int number = 0;
    for (unsigned int i = 0; i < CONTEXT.tests.length; i++) {
        mtb_Test* test = mtb_ListGet(&CONTEXT.tests, i, mtb_Test);

        if (test->type == MTB_TEST_HEADER) {
            printf("\n\033[93m%s\033[0m\n", test->name);
            continue;
        } else {
            const char* status_msg = test->success ? OK_MSG : FAIL_MSG;

            printf("%i/%i [%s]\t%s \t(%s)  [%s:%i]\n",
                   number + 1,
                   CONTEXT.totalCount,
                   status_msg,
                   test->name,
                   test->condition,
                   test->file,
                   test->line);
            number++;
        }
    }

    printf("Summary: \033[32m%i\033[0m/%i", CONTEXT.successCount, CONTEXT.totalCount);
}
