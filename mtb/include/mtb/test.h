#ifndef MTB_TEST_H
#define MTB_TEST_H

#include "defines.h"
#include "mtb/list.h"

typedef enum mtb_TestType {
    MTB_TEST = 0,
    MTB_TEST_HEADER = 1,
} mtb_TestType;

typedef struct mtb_Test {
    mtb_TestType type;
    const char*  name;
    MTB_CODE     success;
    const char*  condition;
    const char*  file;
    int          line;
} mtb_Test;

typedef struct mtb_TestContext {
    mtb_List tests;
    int      totalCount;
    int      successCount;
    int      failCount;
} mtb_TestContext;

extern mtb_TestContext _mtb_TestContext;

void mtb_TestContextCreate();
void mtb_TestContextAdd(mtb_Test test);
void mtb_TestContextDestroy();
void mtb_TestPrintResults();

#define MTB_TEST_INIT() mtb_TestContextCreate()
#define MTB_TEST_CLOSE()          \
    do {                          \
        mtb_TestPrintResults();   \
        mtb_TestContextDestroy(); \
    } while (0)

#define MTB_TEST_RETURN_CODE() return _mtb_TestContext.successCount == _mtb_TestContext.totalCount ? 0 : 1

#define MTB_TEST_HEADER(NAME)          \
    do {                               \
        mtb_TestContextAdd((mtb_Test){ \
            .type = MTB_TEST_HEADER,   \
            .name = NAME,              \
        });                            \
    } while (0)

#define MTB_TEST(NAME, CONDITION)      \
    do {                               \
        mtb_TestContextAdd((mtb_Test){ \
            .name = NAME,              \
            .success = CONDITION,      \
            .condition = #CONDITION,   \
            .file = __FILE__,          \
            .line = __LINE__,          \
        });                            \
    } while (0)

#endif  // !MTB_TEST_H
