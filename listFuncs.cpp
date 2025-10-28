#include "errors.h"
#include "listFuncs.h"
#include "safetyOfList.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>


#define FIRST_SIZE_LIST 20
#define VALUE_CANARY_DATA 6664
#define VALUE_CANARY_NEXT 4095
#define VALUE_CANARY_PREV 16383
#define END_OF_LIST       0
#define EMPTY_CELL        -1

isError_t listInit (list_t* list)
{
    #ifndef NDEBUG
    assert(list);
    #endif
    list->data = (data_t*)calloc(FIRST_SIZE_LIST, sizeof(data_t));
    list->next = (next_t*)calloc(FIRST_SIZE_LIST, sizeof(next_t));
    list->prev = (prev_t*)calloc(FIRST_SIZE_LIST, sizeof(prev_t));

    if (list->data == nullptr ||  list->next == nullptr || list->prev == nullptr)
    {
        setError(ERR_FAIL_INIT);
        return HAVE_ERROR;
    }

    if (setCanary(list))
    {
        setError(ERR_FAIL_CREAT_CANARY);
    }

    list->capasity = FIRST_SIZE_LIST; // capasity consider index of canary
    list->head = 0;
    list->next[list->capasity - 1] = END_OF_LIST;
    list->next[1] = END_OF_LIST;
    list->free = 1;
    list->tail = 1;
    for (int index = 2; index < list->capasity - 1; index++)
    {
        list->next[index] = index + 1;
    }


    for (int index = 1; index < list->capasity - 1; index++)
    {
        list->prev[index] = EMPTY_CELL;
    }

    #ifndef NDEBUG
    assert(list);
    #endif

    return NO_ERRORS;
}

isError_t setCanary (list_t* list)
{
    #ifndef NDEBUG
    assert(list);
    #endif

    list->data[0] = VALUE_CANARY_DATA;
    list->next[0] = VALUE_CANARY_NEXT;
    list->prev[0] = VALUE_CANARY_PREV;

    #ifndef NDEBUG
    assert(list);
    #endif

    return NO_ERRORS;
}

isError_t listInsert (list_t* list, index_t index, data_t value)
{
    #ifndef NDEBUG
    if (listVerify(list, __FILE__, __func__, __LINE__)) return HAVE_ERROR;
    #endif
    if (list->free == list->capasity - 1)
    {
        resizeList(list)
    }
    index_t newFree = 0;
    if (index == 0 && list->head == 0) // adding the first elem in the whole list
    {
        list->data[list->free] = value;
        list->head = 1;
        list->free = 2;
        //list->next[list->next[list->free]] = 0;
        list->tail = list->free - 1;
        return NO_ERRORS;
    }
    if (index + 1 == list->free)
    {
        newFree = list->next[list->free]; // newFree = 3
        //printf("newFree = %d\n", newFree);
        list->next[list->free] = END_OF_LIST;
        list->next[index] = list->free;
        list->data[list->free] = value;
        list->tail = list->free;
        list->prev[list->tail] = index;
        list->prev[index] = index - 1;
        list->free = newFree;
        return NO_ERRORS;
    }
    if (list->next[index] == END_OF_LIST) // if add after the last element
    {
        newFree = list->next[list->free];
        list->next[list->free] = END_OF_LIST;
        list->next[index] = list->free;
        list->data[list->free] = value;
        list->prev[list->free] = index;
        list->tail = list->free;
        list->free = newFree;
        return NO_ERRORS;
    }
    newFree = list->next[list->free]; // usual way
    list->data[list->free] = value;
    list->next[list->free] = list->next[index];
    list->prev[list->free] = list->prev[list->next[index]];
    list->prev[list->next[index]] = list->free;
    list->next[index] = list->free;
    //printf("free = %d\n", list->free);
    //printf("list->next[index] = %d\n", list->next[index]);
    //printf("prev[%d] = %d\n", list->next[index], list->prev[list->next[index]]);
    list->free = newFree;


    #ifndef NDEBUG
    if (listVerify(list, __FILE__, __func__, __LINE__)) return HAVE_ERROR;
    #endif

    return NO_ERRORS;
}

isError_t listDestroy (list_t* list)
{
    #ifndef NDEBUG
    listVerify(list, __FILE__, __func__, __LINE__);
    #endif

    free(list->data);
    free(list->next);
    free(list->prev);
    list->capasity = BAD_VALUE;
    list->free     = BAD_VALUE;
    list->tail     = BAD_VALUE;
    list->head     = BAD_VALUE;

    return NO_ERRORS;
}
