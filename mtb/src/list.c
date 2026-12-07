#include "mtb/list.h"
#include <stdlib.h>
#include <string.h>

mtb_List mtb_ListCreate(size_t capacity, size_t item_size) {
    mtb_List list = {0};

    list.length = 0;
    list.capacity = capacity == 0 ? MTB_LIST_CAPACITY : capacity * 2;
    list.item_size = item_size;
    list.data = calloc(list.capacity, list.item_size);

    return list;
}

void mtb_ListDestroy(mtb_List* list) {
    if (!list) return;

    if (list->data) free(list->data);

    *list = (mtb_List){0};
}

MTB_CODE mtb_ListAppend(mtb_List* list, void* item) {
    if (!list) return MTB_FALSE;

    if (list->length >= list->capacity) {
        list->capacity *= 2;

        void* new_block = realloc(list->data, list->capacity * list->item_size);
        if (!new_block) return MTB_FALSE;

        list->data = new_block;
    }

    memcpy(list->data + list->length * list->item_size, item, list->item_size);
    list->length++;

    return MTB_TRUE;
}

MTB_CODE mtb_ListRemoveAt(mtb_List* list, size_t i) {
    if (!list || !list->data) return MTB_FALSE;

    if (i < list->length) {
        memmove(list->data + i * list->item_size,
                list->data + (i + 1) * list->item_size,
                (list->length - 1) * list->item_size);

        list->length--;
    }

    return MTB_TRUE;
}

void mtb_ListPop(mtb_List* list) {
    if (!list) return;

    if (list->length > 0) {
        list->length--;
    }
}

void* mtb_ListAt(mtb_List* list, size_t i) {
    if (!list || !list->data) return NULL;

    if (i < list->length) {
        return list->data + list->item_size * i;
    }

    return NULL;
}
