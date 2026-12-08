#ifndef TUNG_EVENT_LIST_H
#define TUNG_EVENT_LIST_H

#include "event.h"

typedef struct tung_EventList {
    size_t      length;
    size_t      capacity;
    tung_Event* data;
} tung_EventList;

#define TUNG_EVENT_LIST_SIZE 128  // should be enough

tung_EventList tung_EventListCreate();
void           tung_EventListDestroy(tung_EventList* list);

void        tung_EventListPush(tung_EventList* list, tung_Event* event);
tung_Event* tung_EventListFront(tung_EventList* list);
void        tung_EventListPopFront(tung_EventList* list);

#endif  // !TUNG_EVENT_LIST_H
