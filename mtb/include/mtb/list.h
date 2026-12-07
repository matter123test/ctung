#ifndef MTB_LIST_H
#define MTB_LIST_H

typedef struct mtb_List {
    size_t length;
    size_t capacity;
    size_t item_size;
    char*  data;
} mtb_List;

#define MTB_LIST_CAPACITY       8
#define mtb_List(N, T)          mtb_ListCreate(N, sizeof(T))
#define mtb_ListGet(list, i, T) (T*)mtb_ListAt(list, i)

#define MTB_CODE  _Bool
#define MTB_TRUE  1
#define MTB_FALSE 0

mtb_List mtb_ListCreate(size_t capacity, size_t item_size);
void     mtb_ListDestroy(mtb_List* list);

MTB_CODE mtb_ListAppend(mtb_List* list, void* item);
MTB_CODE mtb_ListRemoveAt(mtb_List* list, size_t i);
void     mtb_ListPop(mtb_List* list);
void*    mtb_ListAt(mtb_List* list, size_t i);

#endif  // !MTB_LIST_H
