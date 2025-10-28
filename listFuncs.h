#ifndef LIST_FUNCS_H
#define LIST_FUNCS_H


#include "errors.h"

typedef double data_t;
typedef int    next_t;
typedef int    prev_t;
typedef int    index_t;

typedef struct list_t
{
    data_t* data;
    next_t* next;
    prev_t* prev;
    index_t head;
    index_t free;
    index_t tail;
    int     capasity;
} list_t;

isError_t setCanary (list_t* list);
isError_t listInit (list_t* list);
isError_t listInsert (list_t* list, index_t index, data_t value);
isError_t listDestroy (list_t* list)

#endif // LIST_FUNCS_H
