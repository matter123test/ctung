#include "tung/events/list.h"
#include <stdlib.h>
#include <string.h>
#include "tung/events/event.h"

tung_EventList tung_EventListCreate() {
    tung_EventList list = {0};

    list.capacity = TUNG_EVENT_LIST_SIZE;
    list.data = malloc(sizeof(tung_Event) * list.capacity);

    return list;
}

void tung_EventListDestroy(tung_EventList* list) {
    if (!list) return;

    if (list) free(list->data);

    *list = (tung_EventList){0};
}

void tung_EventListPush(tung_EventList* list, tung_Event* event) {
    if (!list || !list->data) return;

    if (list->length >= list->capacity) {
        list->capacity *= 2;

        void* new_block = realloc(list->data, list->capacity * sizeof(tung_Event));
        if (!new_block) return;

        list->data = new_block;
    }

    // memcpy(list->data + list->length * list->item_size, item, list->item_size);
    list->data[list->length] = *event;

    list->length++;
}

tung_Event* tung_EventListFront(tung_EventList* list) {
    if (!list || !list->data) return NULL;

    if (list->length > 0) {
        return &list->data[0];
    }

    return NULL;
}

void tung_EventListPopFront(tung_EventList* list) {
    if (!list || !list->data) return;

    // copy of mtb/list.c
    if (list->length > 0) {
        memmove((u8*)list->data,
                (u8*)list->data + sizeof(tung_Event),
                (list->length - 1) * sizeof(tung_Event));
        list->length--;
    }
}
